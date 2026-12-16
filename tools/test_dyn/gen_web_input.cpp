#include "Compressor.h"
#include <cstdio>
#include <random>
int main(){
  const double fs=48000,ioi=0.6; const size_t N=(size_t)(fs*8);
  std::vector<float> L(N),R(N),oL(N),oR(N),g(N); std::mt19937 rg(5); std::uniform_real_distribution<float> u(-1,1);
  for(size_t i=0;i<N;i++){double t=std::fmod(i/fs,ioi),t2=std::fmod(i/fs+ioi,2*ioi);double env=0.5+0.4*std::sin(6.2831853*i/fs*0.35);
    double v=env*(0.5*std::exp(-t*14)*std::sin(6.2831853*60*t)+(t2<0.3?0.3*std::exp(-t2*20)*u(rg):0)+0.12*std::sin(6.2831853*440*i/fs));L[i]=(float)v;R[i]=(float)(v*0.85);}
  FILE*f=fopen("in.f32","wb");fwrite(L.data(),4,N,f);fwrite(R.data(),4,N,f);fclose(f);
  struct S{double thr,ratio,att,rel,knee;}ss[]{{-18,3,10,150,6},{-18,2,10,150,6},{-18,6,10,150,6},{-20,4,1,150,6},{-20,4,30,100,6},{-24,3,30,600,6},{-14,4,0.5,50,0}};
  FILE*o=fopen("gr_cpp.txt","w");
  for(auto&s:ss){jpk::dyn::Params p;p.threshold=s.thr;p.ratio=s.ratio;p.attack=s.att;p.release=s.rel;p.knee=s.knee;p.makeup=0;
    jpk::dyn::Core c(fs);c.set(p);jpk::dyn::Taps t;t.gr=g.data();c.run(L.data(),R.data(),oL.data(),oR.data(),(int)N,nullptr,nullptr,t);
    fprintf(o,"%g %g %g %g %g\n",s.thr,s.ratio,s.att,s.rel,s.knee);for(size_t i=0;i<N;i++)fprintf(o,"%.9g\n",g[i]);}
  fclose(o);
}
