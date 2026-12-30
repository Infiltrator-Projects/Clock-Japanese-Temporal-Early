// SPDX-License-Identifier: GPL-3.0-or-later
#include "loader.hpp"
#include "reference.hpp"
constexpr bool latitude=1,longitude=1,fine_mode=0;
S show(const API *p,Input x,const char *lang="en") {
    context=x.time;
    char b[512]; size_t n=0;
    REQUIRE(p->format(p,lang,x.time,x.offset,x.fine,x.vertical,x.north,x.east,b,sizeof b,&n));
    REQUIRE(n<sizeof b && b[n]==0 && std::strlen(b)==n && n>0);
    return S(b,n);
}
void expect(const API *p,Input x) {
    S reference=reading(x),value=show(p,x);
    if(reference!=value) {
        std::fprintf(stderr,"t=%lld z=%d lat=%.5f lon=%.5f fine=%d vertical=%d expected [%s] got [%s]\n",
        (long long)x.time,x.offset,x.north,x.east,x.fine,x.vertical,reference.c_str(),value.c_str());
        fail(__LINE__,"dial");
    }
}
void test(const API *p,Input x) {
    expect(p,x);
    auto before=reading(x);
    auto b=checked_text([&](char *buf,size_t cap,size_t *length){
        return p->format(p,"en",x.time,x.offset,x.fine,x.vertical,x.north,x.east,buf,cap,length);
    });
    REQUIRE(before==b);
    uint32_t ms=0;
    REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms));
    REQUIRE(ms>0 && ms<=86400000);
    // Check the independent reading throughout the proposed interval as
    // well as the two adjacent milliseconds bracketing its end.
    for(Time n:{Time(0),Time(ms/4),Time(ms/2),Time(ms*3/4),Time(ms-1),Time(ms)}){
        auto probe=x; probe.time+=1000*n;
        expect(p,probe);
        auto text=reading(probe);
        if(n<ms) REQUIRE(text==before);
        else if(before.starts_with("N/A")) REQUIRE(ms<=60000 && (ms==60000 || text!=before));
        else REQUIRE(text!=before);
    }
}
void errors(const API *p){
    char b='?'; size_t n=7; uint32_t t=661;
    REQUIRE(!p->format(nullptr,"en",0,0,true,false,0,0,&b,1,&n) && b=='?' && n==7);
    REQUIRE(!p->next_tick(p,0,0,false,0,0,nullptr));
    REQUIRE(!p->next_tick(nullptr,0,0,true,0,0,&t) && t==661);
    auto reject=[&](double a,double l){
        char buf[512]={'!'};
        REQUIRE(!p->format(p,"en",0,0,false,false,a,l,buf,sizeof buf,&n) && *buf=='!' && n==7);
        REQUIRE(!p->next_tick(p,0,0,true,a,l,&t) && t==661);
    };
    if(latitude) for(double bad:{-91.,91.,std::nan("")}) reject(bad,0);
    if(longitude) for(double bad:{-181.,181.,std::nan("")}) reject(0,bad);
}
#include "regression.hpp"

int main(int argc,char **argv){
    REQUIRE(argc==2 || (argc==3 && !std::strcmp(argv[2],"--model")));
    Plugin m(argv[1]); auto p=m.api;
    REQUIRE(m.info->kind==INFILTRATR_TEMPORAL_RESOURCE_CLOCK && p->next_tick);
    REQUIRE(m.info->supports_seconds==fine_mode && m.info->requires_latitude==latitude &&
            m.info->requires_longitude==longitude);
    errors(p);
    regression(p,argc==3);
    REQUIRE(show(p,{0,0,90,0,false,false})=="N/A 和時");
    for(Time epoch:std::array<Time,9>{-2208988800LL*second,-day,-1,0,43200*second,
        946728000LL*second,951782400LL*second,1704067200LL*second,2147483648LL*second})
        for(Time step:{-1001,-1,0,1,999})
            for(int k=0;k<4;++k) test(p,{epoch+step,k<2?0:19800,0,0,bool(k&1),bool(k&2)});
    for(int i=0;i<512;++i){
        I time=(i*I(1103515245)%15768000000LL-6307200000LL)*second+i*32783;
        test(p,{time,i%2?INT32_MIN:INT32_MAX,(i%127)-63.,(i*47%361)-180.,bool(i&1),bool(i&2)});
    }
    if(latitude) for(double lat:{-90.,90.,-79.,79.})
        for(int i:{0,90,172,264,355})
            test(p,{1704067200000000LL+i*day,0,lat,150.,true,false});
    if(argc==3){
        for(int i=0;i<146097;++i) for(bool fine:{false,true}){
            I phase=(i*I(319752373)+17389)%day;
            expect(p,{946684800000000LL+i*day+phase,(i%27-13)*3600,
                      (i%147)-73.,(i*17%361)-180.,fine,bool(i%3)});
        }
        concurrent([&](size_t i){
            expect(p,{1704067200000000LL+I(i)*day,19800,-36.38,145.36,bool(i&1),bool(i&2)});
        });
        std::puts("japanese-temporal-early passed 146097 days at two precisions and 80000 concurrent readings");
    }
    std::puts("japanese-temporal-early passed dial, boundary, timer, storage and metadata checks");
}
