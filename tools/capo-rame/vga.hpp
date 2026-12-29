// SPDX-License-Identifier: GPL-3.0-only
// Tela indicizzata degli strumenti paesaggi con tavolozza locale facoltativa.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// Tela VGA. Tutto il disegno nasce e rimane a indici discreti, anche nelle prove.
namespace vga {
using byte = unsigned char;
using Point = std::pair<int,int>;
using std::min;
using std::max;
using std::clamp;
constexpr int W=1920,H=1080;
constexpr uint32_t colors[] = {
  0x000000,
// 1..28, zenit e orizzonte
  0x162561,0x172b6a,0x163273,0x133b7c,0x104485,0x0d4c8d,0x085497,
  0x075c9f,0x0263a5,0x006aac,0x0071b3,0x057aba,0x0d83c1,0x188cc8,
  0x2897ce,0x3da1d3,0x52acd7,0x69b7dc,0x7fc0df,0x95c6e0,0xa9cce0,
  0xb9cfe0,0xc9d2db,0xd7d5d9,0xe3d8d5,0xf0dcd2,0xf9dfcb,0xffe6c6,
// 29..41, nuvole
  0x766599,0x957ba9,0xaa8eb9,0xc19dbd,0xdba7b6,0xf5afb0,0xffb392,
  0xffc293,0xffd099,0xffddaa,0xffe7be,0xffefcf,0xfff9e3,
// 42..56, dolomia all'ombra
  0x2d3365,0x393e76,0x41497f,0x4f588b,0x5f6599,0x7475a4,0x8882ad,
  0x9b90b6,0xafa0c0,0xc5b2ca,0xd6c6db,0xdfd7e8,0xeae4ef,0xf4eff2,0xfff6ee,
// 57..71, dolomia al sole
  0x784c69,0x965c70,0xb06c71,0xc87675,0xd88879,0xe69780,0xf5a185,
  0xffb28a,0xffbf87,0xffcf90,0xffde9f,0xffe9b9,0xffeed2,0xfff3e3,0xfffaf0,
// 72..90, piani di profondità
  0x102541,0x11364e,0x174260,0x1e4d72,0x25587d,0x2b6288,0x356f96,
  0x417ba2,0x4e88b0,0x6097bd,0x72a4c6,0x84b1cf,0x92bbd7,0xa3c5dc,
  0xb8ccdf,0xcad3e2,0xd6dae1,0xe1dfdf,0xede3df,
// 91..106, abetine illuminazione fredda
  0x103044,0x153f51,0x1c4d55,0x255d5e,0x306b67,0x3a7b71,0x488b79,
  0x5f9981,0x7fa788,0x98b68d,0xb1c38f,0xc8d094,0xd9da96,0xebe29f,0xfce6ae,0xfff0cc,
// 107..118, boschi e pascoli in luce
  0x333e38,0x3b553c,0x456845,0x587e47,0x709646,0x86ab48,0xa6c048,0xc3ce4a,
  0xdadc58,0xeee46f,0xf9ee89,0xffefb7,
// 119..128, lago / tetti
  0x28688b,0x297e94,0x348e9f,0x45a1ad,0x61b3b5,0x8ccac8,0xbde2d1,
  0x763e44,0xb45042,0xe07343,
// 129..144, ardesia e ombre
  0x150e22,0x1a1025,0x21142b,0x291832,0x301c39,0x3c2140,0x492745,0x592f4d,
  0x683952,0x784658,0x865267,0xa06473,0xb47880,0xd18c89,0xeaa68e,0xf6c29d,
// 145..159, minerali freddi
  0x211b35,0x292340,0x322c4a,0x403551,0x4b405e,0x5c4c6a,0x6f5875,0x856b87,
  0x987e95,0xb396a4,0xc9a7ac,0xe5bfb3,0xf7d8b7,0xffeba9,0xfff5c5,
// 160..175, humus e rocce calde
  0x3b1a2c,0x50202b,0x652c33,0x793537,0x8a4133,0x9d4f33,0xb45e33,0xc97035,
  0xdd843d,0xeb9949,0xf6af57,0xffc769,0xffda85,0xffe69b,0xffefb5,0xfffacf,
// 176..191, muschio e fiori
  0x122520,0x22301b,0x35411a,0x484d1b,0x606019,0x76751e,0x858d20,0x9ca524,
  0xb6bd20,0xc7d42f,0xe6e842,0xf5f166,0xfff792,0xffee55,0xff7855,0xd1bbff
};
static_assert(std::size(colors)==192);
constexpr int bayer[4][4]={{0,8,2,10},{12,4,14,6},{3,11,1,9},{15,7,13,5}};
inline double dither(int x,int y){return (bayer[x&3][y&3]-7.5)/16.;}
inline int ir(double f){return int(std::round(f));}
inline int idx(double f,int a,int b){return clamp(ir(f),a,b);}
inline double sq(double x){return x*x;}
inline uint32_t hash(int x,int y=0,int seed=0){
  uint32_t h=uint32_t(x)*0x9e3779b9u+uint32_t(y)*0x85ebca77u+uint32_t(seed)*0x11283aedu;
  h=(h^(h>>16))*0x7feb352du; h=(h^(h>>15))*0x846ca68bu;return h^(h>>16);
}
inline double sample(int x,int y=0,int seed=0){return (hash(x,y,seed)>>8)/8388608.0-1;}
inline double mix(double a,double b,double t){return a+(b-a)*t;}
inline double noise(double x,double y=0,int seed=0){
  int i=int(floor(x)),j=int(floor(y));x-=i;y-=j;
  return mix(mix(sample(i,j,seed),sample(i+1,j,seed),x),
             mix(sample(i,j+1,seed),sample(i+1,j+1,seed),x),y);
}
inline std::mt19937 gen(631);
inline int rnd(int a,int b){return a+int(gen()%uint32_t(b-a+1));}
struct Profile {
  std::vector<Point> p;
  Profile(std::initializer_list<Point> a):p(a){}
  double operator()(double x) const {
    auto it=std::upper_bound(p.begin(),p.end(),x,[](double a,Point b){return a<b.first;});
    if(it==p.begin())return it->second;
    if(it==p.end())return p.back().second;
    auto [x1,y1]=*it;auto [x0,y0]=*--it;
    return mix(y0,y1,(x-x0)/(x1-x0));
  }
};
// Sezione di scrittura PNG indicizzati nativi, sola dipendenza libz.
extern "C" int compress2(byte*,unsigned long*,const byte*,unsigned long,int);
extern "C" unsigned long compressBound(unsigned long);
extern "C" unsigned long crc32(unsigned long,const byte*,unsigned);
class Canvas {
public:
  int w,h;
  std::vector<byte> v;
  Canvas(int x=W,int y=H,byte color=0):w(x),h(y),v(w*h,color){}
  byte& at(int x,int y){return v[y*w+x];}
  int get(int x,int y)const {return (unsigned(x)<unsigned(w)&&unsigned(y)<unsigned(h))?v[y*w+x]:0;}
  void p(int x,int y,int c){if(unsigned(x)<unsigned(w)&&unsigned(y)<unsigned(h))at(x,y)=byte(c);}
  void span(int x0,int x1,int y,int c){for(int x=x0;x<=x1;++x)p(x,y,c);}
  void box(int x0,int y0,int x1,int y1,int c){for(int y=y0;y<=y1;++y)span(x0,x1,y,c);}
  void line(int x,int y,int xx,int yy,int c){
    int dx=abs(xx-x),dy=-abs(yy-y),sx=(xx>x?1:-1),sy=(yy>y?1:-1),e=dx+dy;
    for(;;){p(x,y,c);if(x==xx&&y==yy)return;int ee=2*e;
      if(ee>=dy)e+=dy,x+=sx;
      if(ee<=dx)e+=dx,y+=sy;
    }
  }
  void poly(std::initializer_list<Point> pts,int c){
    int lo=h,hi=-1;for(auto [x,y]:pts)lo=min(lo,y),hi=max(hi,y);
    for(int y=lo;y<=hi;y++){
      std::vector<int> cuts;auto [px,py]=*(pts.end()-1);
      for(auto [x1,y1]:pts){
        if((py<=y&&y<y1)||(y1<=y&&y<py))cuts.push_back(px+ir(double(y-py)*(x1-px)/(y1-py)));
        px=x1;py=y1;
      }
      std::sort(cuts.begin(),cuts.end());
      for(int n=1;n<int(cuts.size());n+=2)span(cuts[n-1],cuts[n],y,c);
    }
  }
  void save(const std::string &name,bool alpha=false,const uint32_t* tavolozza=colors)const{
    std::vector<byte> png{137,80,78,71,13,10,26,10};
    auto uint=[](std::vector<byte>& where,unsigned k){for(int i=24;i>=0;i-=8)where.push_back(byte(k>>i));};
    auto chunk=[&](const char* type,const std::vector<byte>& data){
      uint(png,data.size());size_t base=png.size();
      png.insert(png.end(),type,type+4);png.insert(png.end(),data.begin(),data.end());
      uint(png,crc32(0,png.data()+base,data.size()+4));
    };
    std::vector<byte> hdr;uint(hdr,w);uint(hdr,h);hdr.insert(hdr.end(),{8,3,0,0,0});chunk("IHDR",hdr);
    std::vector<byte> pal;for(int i=0;i<192;i++){auto c=tavolozza[i];pal.insert(pal.end(),{byte(c>>16),byte(c>>8),byte(c)});}
    chunk("PLTE",pal);if(alpha)chunk("tRNS",{0});
    std::vector<byte> dat; dat.reserve(v.size()+h);
    for(int y=0;y<h;y++){dat.push_back(0);dat.insert(dat.end(),v.begin()+w*y,v.begin()+w*(y+1));}
    unsigned long n=compressBound(dat.size());std::vector<byte> z(n);
    if(compress2(z.data(),&n,dat.data(),dat.size(),9))throw std::runtime_error("compressione");
    z.resize(n);chunk("IDAT",z);chunk("IEND",{});
    std::ofstream out(name+".new",std::ios::binary);
    out.write(reinterpret_cast<char*>(png.data()),png.size());out.close();
    if(!out)throw std::runtime_error(name);
    std::filesystem::rename(name+".new",name);
  }
};
}
