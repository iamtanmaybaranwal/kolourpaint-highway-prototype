#include <QImage>
#include <cstdio>
#include <cstdlib>
#include "blitz.h"
int main(int c,char**v){int w=atoi(v[1]),h=atoi(v[2]);bool e=v[3][0]=='e';QImage i(w,h,QImage::Format_ARGB32_Premultiplied);i.fill(0xff808080);
 QImage r=e?Blitz::emboss(i,0,1):Blitz::gaussianSharpen(i,2.5f,3.0f);printf("ok %dx%d\n",r.width(),r.height());}
