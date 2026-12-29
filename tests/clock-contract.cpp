// SPDX-License-Identifier: GPL-3.0-or-later
#include "reference.hpp"
#include <infiltratr/temporal_clock_resource.h>
#include <array>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <limits>
#include <thread>
#include <string_view>

namespace {
using reference::Case;
using reference::Time;
using reference::S;
using reference::D;
using API = InfiltratrTemporalClockProvider;
using Metadata = InfiltratrTemporalResourceMetadata;
constexpr double lat = -36.4, lon = 145.35;
constexpr bool requires_latitude = true, requires_longitude = true;
constexpr bool supports_seconds = false;
constexpr char id[]="japanese-temporal-early";
constexpr char title[]="Early Edo Japanese Temporal Clock";
const API *provider{};
#define CHECK(condition) do { if (!(condition)) { std::fprintf(stderr,"%s failed line %d  %s\n",id,__LINE__,#condition); std::abort(); } } while (false)

std::string face(Case x,bool vertical=false,const char *tag="en_AU")
{
    char buf[256]; std::size_t n=999;
    CHECK(provider->format(provider,tag,x.t,x.z,x.fine,vertical,x.lat,x.lon,buf,sizeof buf,&n));
    CHECK(n && n<sizeof buf && buf[n]==0 && std::strlen(buf)==n);
    return {buf,n};
}
std::uint32_t wait(Case x)
{
    std::uint32_t d=0;
    CHECK(provider->next_tick(provider,x.t,x.z,x.fine,x.lat,x.lon,&d) && d);
    return d;
}
Case advance(Case x,unsigned ms)
{
    x.t+=static_cast<Time>(ms)*1000;
    return x;
}
void check_time(Case x)
{
    const auto label=face(x);
    const auto expected=reference::expected_label(x);
    if (label!=expected) {
        std::fprintf(stderr,"t=%lld offset=%d fine=%d lat=%.15g lon=%.15g [%s] expected [%s]\n",
                     static_cast<long long>(x.t),x.z,x.fine,x.lat,x.lon,label.c_str(),expected.c_str());
        std::abort();
    }
    auto stacked=face(x,true);
    CHECK(!stacked.empty() && stacked.back()!='\n');
    const auto d=wait(x);
    const bool unavailable=label.starts_with("N/A");
    const auto before=face(advance(x,d-1));
    const auto after=face(advance(x,d));
    if (before!=label || (unavailable ? d>60000 || (d<60000 && after==label) : after==label)) {
        std::fprintf(stderr,"timer t=%lld offset=%d fine=%d lat=%.15g lon=%.15g d=%u [%s] [%s] [%s]\n",
            static_cast<long long>(x.t),x.z,x.fine,x.lat,x.lon,d,label.c_str(),before.c_str(),after.c_str());
        std::abort();
    }
}
void reject(Case x)
{
    std::array<char,256> buf;
    buf.fill('U'); const auto initial=buf;
    std::size_t n=7777; std::uint32_t d=3333;
    CHECK(!provider->format(provider,"en_AU",x.t,x.z,x.fine,false,x.lat,x.lon,buf.data(),buf.size(),&n));
    CHECK(n==7777 && buf==initial);
    CHECK(!provider->next_tick(provider,x.t,x.z,x.fine,x.lat,x.lon,&d) && d==3333);
}

void test_buffers(InfiltratrTemporalClockModule *module)
{
    const char *locales[]={nullptr,"en_AU","ja_JP","zh_TW","zh-Hant-HK","ko_KR","ar_EG",
        "ru_RU","it_IT","fr_FR","pt_BR","de_DE","es_ES","ZH-TW","jaunty",""};
    unsigned failures=0;
    for (const auto *tag:locales) for (bool fine:{false,true}) for (bool v:{false,true}) {
        const Case x{1798540215111222,19800,fine,lat,lon};
        const auto s=face(x,v,tag);
        std::array<char,258> bytes;
        bytes.fill('U'); const auto saved=bytes;
        std::size_t n=7777;
        for (std::size_t cap=0; cap<=s.size(); ++cap) {
            CHECK(!provider->format(provider,tag,x.t,x.z,fine,v,lat,lon,bytes.data()+1,cap,&n));
            CHECK(bytes==saved && n==7777);
            CHECK(!infiltratr_temporal_clock_format(module,tag,x.t,x.z,fine,v,lat,lon,bytes.data()+1,cap,&n));
            CHECK(bytes==saved && n==7777);
            ++failures;
        }
        CHECK(provider->format(provider,tag,x.t,x.z,fine,v,lat,lon,bytes.data()+1,s.size()+1,&n));
        CHECK(n==s.size() && s==bytes.data()+1 && bytes.front()=='U' && bytes[n+2]=='U');
        CHECK(provider->format(provider,tag,x.t,x.z,fine,v,lat,lon,bytes.data(),256,nullptr));
        CHECK(infiltratr_temporal_clock_format(module,tag,x.t,x.z,fine,v,lat,lon,bytes.data(),256,&n));
        CHECK(n==s.size() && s==bytes.data());
        std::uint32_t d=0;
        CHECK(infiltratr_temporal_clock_next_tick(module,x.t,x.z,x.fine,x.lat,x.lon,&d));
        CHECK(d==wait(x));
    }
    const auto nan=std::numeric_limits<double>::quiet_NaN();
    const auto inf=std::numeric_limits<double>::infinity();
    if (requires_latitude) for (double y:{-91.,91.,nan,inf}) reject({0,0,false,y,0});
    if (requires_longitude) for (double y:{-181.,181.,nan,inf}) reject({0,0,false,0,y});
    CHECK(!provider->format(provider,nullptr,0,0,true,true,lat,lon,nullptr,256,nullptr));
    CHECK(!provider->next_tick(provider,0,0,true,lat,lon,nullptr));
    std::printf("%u failed capacities preserved in both direct and Common calls\n",failures);
}

void parallel()
{
    std::array<Case,24> cases{};
    std::array<std::string,24> labels;
    std::array<unsigned,24> timers{};
    for (unsigned i=0;i<cases.size();++i) {
        cases[i]={-D+Time{i}*7404013327LL,39600,bool(i&1),lat,lon};
        labels[i]=face(cases[i],i&2); timers[i]=wait(cases[i]);
    }
    std::array<std::thread,8> workers;
    for (unsigned j=0;j<workers.size();++j) workers[j]=std::thread([&,j] {
        for (unsigned i=0;i<5000;++i) {
            const auto idx=(i+3*j)%cases.size();
            CHECK(face(cases[idx],idx&2)==labels[idx] && wait(cases[idx])==timers[idx]);
        }
    });
    for (auto &th:workers) th.join();
    std::puts("80000 concurrent calls across 8 threads passed");
}

void regressions()
{
    const Case recovery{1768521587954000LL,0,true,69.65,18.96};
    CHECK(face(recovery).starts_with("N/A") && !face(advance(recovery,1)).starts_with("N/A"));
    CHECK(wait(recovery)==1);
    auto earlier=recovery;
    earlier.t-=29999*1000;
    CHECK(wait(earlier)==30000);
    reject({0,0,false,91,0});
    CHECK(face({0,0,false,0,0})=="I · 四 bells");
    CHECK(face({0,0,false,0,0},false,"ja_JP")=="亥の刻 · 四つ");
    CHECK(face({0,0,false,0,0},false,"zh-Hant-TW")=="亥刻 · 四聲");
    CHECK(face({0,0,false,0,0},false,"zh_CN")=="亥刻 · 四声");
}

void model(bool extended)
{
    // Regular sweep plus independently varied coordinates, offsets and
    // fractions. Full mode covers every day of a 400-year Gregorian cycle.
    const unsigned days=extended?146097:1827;
    const Time start=extended?-62091*D:18628*D;
    constexpr int offsets[]{0,19800,39600,-43200,50400,INT32_MIN,INT32_MAX,1234};
    std::uint64_t seed=20261230;
    for(unsigned i=0;i<days;++i) {
        seed=seed*6364136223846793005ULL+1442695040888963407ULL;
        const auto t=start+i*D+static_cast<Time>(seed%D);
        const double y=i%13==0 ? 90.0 : (static_cast<int>(seed%17801)-8900)/100.0;
        const double x=i%17==0 ? -180.0 : (static_cast<int>((seed>>20)%36001)-18000)/100.0;
        for (bool fine:{false,true}) check_time({t,offsets[i%8],fine,y,x});
    }
    unsigned edges=0;
    for (Time day:{-25567LL,-1LL,0LL,10957LL,11016LL,19723LL,20089LL,47482LL})
        for (int delta:{-60000001,-1000000,-1001,-1000,-1,0,1,1000,999999,60000000})
            for (bool fine:{false,true}) {
                check_time({day*D+delta,39600,fine,lat,lon});
                ++edges;
            }
    const auto timers=2*days+edges;
    CHECK(timers>=3814);
    std::printf("%s model passed %u labels and %u first-change checks\n",id,timers,timers);
}
} // namespace

int main(int argc,char **argv)
{
    if (argc!=2 && !(argc==3 && std::string_view(argv[2])=="--model")) return 2;
    void *file=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);
    CHECK(file);
    auto get=reinterpret_cast<InfiltratrTemporalClockProviderEntry>(
        dlsym(file,INFILTRATR_TEMPORAL_CLOCK_PROVIDER_SYMBOL));
    CHECK(get);
    provider=get();
    CHECK(provider && provider->struct_size==sizeof(API) && provider->abi_version==1);
    CHECK(provider->format && provider->next_tick && !std::strcmp(provider->clock_id,id));
    auto *module=infiltratr_temporal_clock_module_open(argv[1]);
    CHECK(module);
    const Metadata *meta=infiltratr_temporal_clock_module_metadata(module);
    CHECK(meta && !std::strcmp(meta->id,id) && !std::strcmp(meta->name,title));
    CHECK(meta->supports_seconds==supports_seconds &&
          meta->requires_latitude==requires_latitude && meta->requires_longitude==requires_longitude);
    test_buffers(module);
    regressions();
    model(argc==3);
    if (argc==2) parallel();
    infiltratr_temporal_clock_module_free(module);
    CHECK(dlclose(file)==0);
}
