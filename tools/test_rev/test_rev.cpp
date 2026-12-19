#include "RevCore.h"
#include <cstdio>
#include <random>
using namespace jpk::rev;
static int fails=0;
#define CHECK(c,m) do{bool ok_=(c);std::printf("  %-60s %s\n",m,ok_?"OK":"FAIL");if(!ok_)++fails;}while(0)
int main(){
  { Core c(48000); Params p; p.mix=0; c.setParams(p,true); std::mt19937 g(1); std::uniform_real_distribution<float> d(-1,1);
    std::vector<float> l(4800),r(4800),l0,r0; for(auto&x:l)x=d(g); for(auto&x:r)x=d(g); l0=l;r0=r; c.process(l.data(),r.data(),4800);
    CHECK(l==l0&&r==r0,"mix 0 is bit-exact"); }
  const char* tn[3]={"Room","Plate","Hall"};
  for(int t=0;t<3;++t) for(double dec:{0.5,1.4,3.5}){
    Params p; p.type=(Type)t; p.decay=dec; auto a=analyse(p);
    // energy of IR at mix 1
    Core c(48000); p.mix=1; c.setParams(p,true); int n=48000*10; std::vector<float> in(n,0),zl(n),zr(n); in[0]=1; c.processWet(in.data(),in.data(),zl.data(),zr.data(),n);
    double e=0; for(float x:zl)e+=double(x)*x;
    std::printf("  %s decay %.1f -> RT60 %.2f  energy %.3f  low %.1f high %.1f\n",tn[t],dec,a.rt60,e,a.lowDb,a.highDb);
    CHECK(std::abs(a.rt60-dec)<0.25*dec+0.1,"measured RT60 near the setting");
  }
  { Params p; p.lowHz=300;p.highHz=6000; auto a=analyse(p); Params q; auto b=analyse(q); std::printf("  cuts: low %.1f->%.1f high %.1f->%.1f\n",b.lowDb,a.lowDb,b.highDb,a.highDb);
    CHECK(a.lowDb<b.lowDb-3&&a.highDb<b.highDb-3,"low/high cut reduce band energy"); }
  { Core c(44100); Params p; p.mix=1; p.decay=2; c.setParams(p,true); int n=44100*3; std::vector<float> in(n,0),zl(n),zr(n); in[0]=1; c.processWet(in.data(),in.data(),zl.data(),zr.data(),n);
    bool fin=true; for(float x:zl) fin&=std::isfinite(x); CHECK(fin,"44.1 kHz finite"); }
  std::printf(fails?"%d FAILED\n":"ALL OK\n",fails); return fails?1:0; }
