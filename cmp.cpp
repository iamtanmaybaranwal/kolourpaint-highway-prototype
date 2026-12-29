#include <QImage>
#include <QRandomGenerator>
#include <cstdio>
#include "BlitzPacked.h"
#include "BlitzNew.h"
#include "BlitzOld.h"
int main(){long b1=0,b2=0,n1=0,n2=0;for(int w=3;w<40;w++)for(int h=3;h<14;h++)for(int k=0;k<3;k++){QRandomGenerator g(w*h+k);QImage i(w,h,QImage::Format_ARGB32);for(int y=0;y<h;y++)for(int x=0;x<w;x++)i.setPixel(x,y,g.generate());i=i.convertToFormat(QImage::Format_ARGB32_Premultiplied);
QImage p=i,q=i,o=i;QImage a=k==0?BlitzPacked::emboss(p,0,1):BlitzPacked::gaussianSharpen(p,k==1?2.5f:.1f,3);QImage c=k==0?BlitzNew::emboss(q,0,1):BlitzNew::gaussianSharpen(q,k==1?2.5f:.1f,3);n1++;b1+=a!=c;
if(w>=9){QImage e=k==0?BlitzOld::emboss(o,0,1):BlitzOld::gaussianSharpen(o,k==1?2.5f:.1f,3);n2++;b2+=e!=a;}}
printf("packed vs planar: %ld images, %ld differ\npacked vs original (w>=9): %ld images, %ld differ\n",n1,b1,n2,b2);}
