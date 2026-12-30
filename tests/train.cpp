// SPDX-License-Identifier: GPL-3.0-or-later
#include <infiltratr/temporal_clock_resource.h>
using API=InfiltratrTemporalClockProvider;
using I=int64_t;
extern "C" const API *infiltratr_temporal_clock_provider_v1() noexcept;
static uint64_t exercise(const API *p,int i) {
    char buf[512];
    size_t n=0;
    I t=946684800000000LL+I(i)*791912345LL;
    unsigned delay=0;
    if (!p->format(p,i%2?"en":"ja",t,(i%25-12)*3600,i&1,i&2,
                   (i%151)-75,(i%351)-175,buf,sizeof buf,&n)) return 0;
    if (!p->next_tick(p,t,0,i&1,(i%151)-75,(i%351)-175,&delay)) return 0;
    return n+delay+static_cast<unsigned char>(buf[0]);
}
int main(){
    const auto p=infiltratr_temporal_clock_provider_v1();
    for (int i=0;i<8192;++i) if(!exercise(p,i)) return 1;
}
