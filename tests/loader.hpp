// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <infiltratr/temporal_clock_resource.h>
#include <dlfcn.h>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <string>
#include <thread>
#include <vector>
#include <algorithm>
#include <atomic>

using I = std::int64_t;
using API = InfiltratrTemporalClockProvider;
using Info = InfiltratrTemporalResourceMetadata;
inline thread_local I context = 0;
[[noreturn]] inline void fail(int line, const char *test) {
    std::fprintf(stderr,"japanese-temporal-early at %lld, line %d failed %s\n",
                 static_cast<long long>(context),line,test);
    std::exit(1);
}
#define REQUIRE(expr) do { if (!(expr)) fail(__LINE__,#expr); } while(false)
class Plugin {
    void *handle;
    template<class T> const T *entry(const char *symbol) {
        auto fn = reinterpret_cast<const T*(*)()>(dlsym(handle,symbol));
        REQUIRE(fn);
        auto obj=fn();
        REQUIRE(obj && obj->struct_size==sizeof(T) && obj->abi_version==1);
        return obj;
    }
public:
    const API *api;
    const Info *info;
    explicit Plugin(const char *path):handle(dlopen(path,RTLD_NOW|RTLD_LOCAL)) {
        if (!handle) fail(__LINE__,dlerror());
        info=entry<Info>("infiltratr_temporal_resource_metadata_v1");
        api=entry<API>("infiltratr_temporal_clock_provider_v1");
        REQUIRE(info->id && !std::strcmp(info->id,"japanese-temporal-early"));
        REQUIRE(info->name && !std::strcmp(info->name,"Early Edo Japanese Temporal Clock"));
        REQUIRE(api->clock_id && !std::strcmp(info->id,api->clock_id));
        REQUIRE(api->format);
    }
    ~Plugin(){REQUIRE(dlclose(handle)==0);}
    Plugin(const Plugin&)=delete;
    Plugin& operator=(const Plugin&)=delete;
};
// The callback must make one atomic write, including a terminator.
template<class F> std::string checked_text(F write) {
    std::array<char,514> bytes;
    bytes.fill('~');
    size_t n=812;
    REQUIRE(write(bytes.data()+1,512,&n));
    REQUIRE(n>0 && n<512 && !bytes[n+1] && bytes.front()=='~' && bytes[n+2]=='~');
    std::string text(bytes.data()+1,n);
    REQUIRE(text.find('\0')==std::string::npos);
    bytes.fill('!');
    auto pristine=bytes;
    for (size_t cap=0; cap<=n; ++cap) {
        size_t old=1122;
        REQUIRE(!write(bytes.data()+1,cap,&old) && old==1122 && bytes==pristine);
        REQUIRE(!write(nullptr,cap+1,&old) && old==1122);
    }
    REQUIRE(write(bytes.data()+1,n+1,nullptr));
    REQUIRE(!std::memcmp(bytes.data()+1,text.c_str(),n+1));
    REQUIRE(bytes.front()=='!' && bytes[n+2]=='!');
    return text;
}
template<class F> void concurrent(F check) {
    std::array<std::thread,8> workers;
    for (size_t i=0;i<workers.size();++i)
        workers[i]=std::thread([=] {for(int j=0;j<10000;++j) check((j+53*i)%367);});
    for(auto &w: workers) w.join();
}
