#include <QImage>
#include <QRandomGenerator>
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <hwy/targets.h>
#include "BlitzOld.h"
#include "BlitzNew.h"
#include "BlitzPacked.h"
#include "convolve_hwy.h"
extern bool g_plain;
static QImage make(int w,int h,uint seed){ QRandomGenerator g(seed); QImage i(w,h,QImage::Format_ARGB32);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++) i.setPixel(x,y,g.generate()); return i.convertToFormat(QImage::Format_ARGB32_Premultiplied);}
struct Case{const char*n;float r,s;bool emb;int rep;};
struct Old{static QImage emboss(QImage&q,float r,float s){return BlitzOld::emboss(q,r,s);} static QImage gaussianSharpen(QImage&q,float r,float s){return BlitzOld::gaussianSharpen(q,r,s);}};
struct New{static QImage emboss(QImage&q,float r,float s){return BlitzNew::emboss(q,r,s);} static QImage gaussianSharpen(QImage&q,float r,float s){return BlitzNew::gaussianSharpen(q,r,s);}};
struct Pk{static QImage emboss(QImage&q,float r,float s){return BlitzPacked::emboss(q,r,s);} static QImage gaussianSharpen(QImage&q,float r,float s){return BlitzPacked::gaussianSharpen(q,r,s);}};
template<class T> static QImage run(const QImage&in,const Case&c){ QImage q=in; for(int i=0;i<c.rep;i++) q=c.emb?T::emboss(q,c.r,c.s):T::gaussianSharpen(q,c.r,c.s); return q;}
static double med(auto f){ std::vector<double>v; f(); for(int i=0;i<7;i++){auto a=std::chrono::steady_clock::now(); f(); v.push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-a).count());} std::sort(v.begin(),v.end()); return v[3];}
template<class T> static void exact(const char*name,Case*cs,int nc){ long bad=0,tot=0; convolveSetTargets(0); // start from all CPU targets
  for(int64_t t: hwy::SupportedAndGeneratedTargets()){ convolveSetTargets(t);
    for(int k=0;k<nc;k++)for(int w:{16,17,31,33,63,65,127,255,257})for(int h:{16,37}){QImage in=make(w,h,w*h);
      QImage a=run<Old>(in,cs[k]),z=run<T>(in,cs[k]); for(int y=0;y<h;y++)for(int x=0;x<w;x++){tot++;bad+=a.pixel(x,y)!=z.pixel(x,y);}}}
  printf("%s: %ld pixels, %ld mismatches\n",name,tot,bad); convolveSetTargets(0);}
int main(int argc,char**){
  // parameters KolourPaint itself computes for strengths 1,5,10 and emboss
  auto sh=[](int st,const char*n){return Case{n,float(0.1+(st-1)*2.4/9),float(0.5+(st-1)*2.5/9),false,qRound(1+(st-1)/9.0)};};
  Case cs[]={sh(1,"sharpen-1"),sh(5,"sharpen-5"),sh(10,"sharpen-10"),{"emboss",0,1,true,1}};
  exact<Pk>("option A, packed",cs,4); exact<New>("option B, separate rows",cs,4);
  if(argc>1) return 0;
  QImage in=make(3840,2160,7);
  for(auto&c:cs){ convolveSetTargets(0); double o=med([&]{run<Old>(in,c);}); printf("%-10s current=%.0f ms\n",c.n,o);
    for(int64_t t: hwy::SupportedAndGeneratedTargets()){convolveSetTargets(t); double p=med([&]{run<New>(in,c);}),q=med([&]{run<Pk>(in,c);});
      printf("   %-9s A packed=%.0f ms (%.1fx)   B separate=%.0f ms (%.1fx)\n",hwy::TargetName(t),q,o/q,p,o/p);} fflush(stdout);} }
