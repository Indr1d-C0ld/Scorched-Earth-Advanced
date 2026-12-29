// SPDX-License-Identifier: GPL-3.0-only
#include "frame.hpp"
#include <png.h>
#include <algorithm>
#include <array>
#include <numbers>
#include <stdexcept>
#include <unordered_map>

namespace sea {
Palette::Palette() {
    const unsigned colors[] = {
        0x070b1c,0x10172e,0x172942,0x27405b,0x476487,0x7291af,0xb6cddb,0xf6faf4,
        0x372039,0x693533,0x915334,0xbc7337,0xda9239,0xf4b94e,0xffdb83,0xfff0c2,
        0x125559,0x198b95,0x46d5ca,0xacfff2,0x632239,0xab3f33,0xea5844,0xff8c4d,
        0x3c3348,0x68586a,0x99828a,0xdac6b7,0xf82e1c,0xffae19,0xffef49,0xffffbf};
    static_assert(std::size(colors)+Black==256);
    rgba.fill(0xff000000);
    for(int i=0;i<32;++i) rgba[Black+i]=0xff000000|colors[i];
}

Image Palette::load(const fs::path& path,bool world) {
    png_image png{};
    png.version=PNG_IMAGE_VERSION;
    if(!png_image_begin_read_from_file(&png,path.string().c_str()))
        throw std::runtime_error(path.string()+": "+png.message);
    if(png.width>duel::W||png.height>duel::H) {
        png_image_free(&png);
        throw std::runtime_error("Dimensioni non valide: "+path.string());
    }
    png.format=PNG_FORMAT_RGBA;
    std::vector<Index> bytes(PNG_IMAGE_SIZE(png));
    if(!png_image_finish_read(&png,nullptr,bytes.data(),0,nullptr))
        throw std::runtime_error(path.string()+": "+png.message);
    Image result(int(png.width),int(png.height));
    int start=world?1:192;
    int& count=world?nWorld:nUnits;
    std::unordered_map<RGB,Index> keys;
    for(int i=start;i<start+count;++i) keys[rgba[i]]=Index(i);
    for(size_t p=0;p<result.data.size();++p) {
        auto b=&bytes[4*p];
        if(b[3]==0) continue;
        if(b[3]!=255) throw std::runtime_error("Alpha non binaria in "+path.string());
        RGB rgb=0xff000000U|(RGB(b[0])<<16)|(RGB(b[1])<<8)|b[2];
        auto [it,inserted]=keys.try_emplace(rgb,Index(start+count));
        if(inserted) {
            if(count>=(world?191:32)) throw std::runtime_error("Tavolozza esaurita: "+path.string());
            rgba[start+count++]=rgb;
        }
        result.data[p]=it->second;
    }
    return result;
}

void Frame::save(const fs::path& path,const Palette& palette) const {
    png_image png{};
    png.version=PNG_IMAGE_VERSION; png.width=w; png.height=h;
    png.format=PNG_FORMAT_RGB_COLORMAP; png.colormap_entries=256;
    std::array<Index,3*256> map{};
    for(int i=0;i<256;++i) {
        const RGB rgb=palette.rgba[i];
        map[3*i]=Index(rgb>>16); map[3*i+1]=Index(rgb>>8); map[3*i+2]=Index(rgb);
    }
    if(!png_image_write_to_file(&png,path.string().c_str(),0,data.data(),0,map.data()))
        throw std::runtime_error(path.string()+": "+png.message);
}

void Frame::rect(int x,int y,int width,int height,Index color) {
    int left=std::max(0,x), right=std::min(w,x+width);
    if(right<=left) return;
    for(int row=std::max(0,y);row<std::min(y+height,h);++row)
        std::fill_n(&data[row*w+left],right-left,color);
}

void Frame::disc(int x,int y,int radius,Index color) {
    for(int j=-radius;j<=radius;++j) {
        int dx=int(std::sqrt(radius*radius-j*j));
        rect(x-dx,y+j,dx*2+1,1,color);
    }
}

void Frame::line(int x,int y,int x2,int y2,Index color) {
    int dx=std::abs(x2-x),dy=-std::abs(y2-y),sx=x<x2?1:-1,sy=y<y2?1:-1;
    int e=dx+dy;
    for(;;) {
        put(x,y,color);
        if(x==x2 && y==y2) break;
        int e2=2*e;
        if(e2>=dy) { e+=dy; x+=sx; }
        if(e2<=dx) { e+=dx; y+=sy; }
    }
}

void Frame::panel(int x,int y,int width,int height) {
    auto plate=[&](int inset,Index color){
        int l=x+inset,t=y+inset,dx=width-inset*2,dy=height-inset*2;
        rect(l+3,t,dx-6,dy,color); rect(l+1,t+1,dx-2,dy-2,color);
        rect(l,t+3,dx,dy-6,color);
    };
    plate(0,Black);plate(1,Oak);plate(2,Copper);plate(3,Black);plate(4,Midnight);
    rect(x+4,y+1,width-8,1,Cream);rect(x+5,y+4,width-10,1,Steel);
    for(int xx:{x+3,x+width-4}) for(int yy:{y+3,y+height-4}){
        rect(xx-1,yy-1,3,3,Umber);rect(xx-1,yy-1,2,2,Gold);put(xx-1,yy-1,Ivory);
    }
}

static std::array<unsigned char,7> glyph(char c) {
    switch(c) {
    case 'A': return {14,17,17,31,17,17,17};
    case 'B': return {30,17,17,30,17,17,30};
    case 'C': return {15,16,16,16,16,16,15};
    case 'D': return {30,17,17,17,17,17,30};
    case 'E': return {31,16,16,30,16,16,31};
    case 'F': return {31,16,16,30,16,16,16};
    case 'G': return {15,16,16,23,17,17,15};
    case 'H': return {17,17,17,31,17,17,17};
    case 'I': return {14,4,4,4,4,4,14};
    case 'J': return {7,2,2,2,2,18,12};
    case 'K': return {17,18,20,24,20,18,17};
    case 'L': return {16,16,16,16,16,16,31};
    case 'M': return {17,27,21,21,17,17,17};
    case 'N': return {17,25,25,21,19,19,17};
    case 'O': return {14,17,17,17,17,17,14};
    case 'P': return {30,17,17,30,16,16,16};
    case 'Q': return {14,17,17,17,21,18,13};
    case 'R': return {30,17,17,30,20,18,17};
    case 'S': return {15,16,16,14,1,1,30};
    case 'T': return {31,4,4,4,4,4,4};
    case 'U': return {17,17,17,17,17,17,14};
    case 'V': return {17,17,17,17,17,10,4};
    case 'W': return {17,17,17,21,21,21,10};
    case 'X': return {17,17,10,4,10,17,17};
    case 'Y': return {17,17,10,4,4,4,4};
    case 'Z': return {31,1,2,4,8,16,31};
    case '0': return {14,17,19,21,25,17,14};
    case '1': return {4,12,4,4,4,4,14};
    case '2': return {14,17,1,2,4,8,31};
    case '3': return {30,1,1,14,1,1,30};
    case '4': return {2,6,10,18,31,2,2};
    case '5': return {31,16,16,30,1,1,30};
    case '6': return {14,16,16,30,17,17,14};
    case '7': return {31,1,2,4,8,8,8};
    case '8': return {14,17,17,14,17,17,14};
    case '9': return {14,17,17,15,1,1,14};
    case '%': return {24,25,2,4,8,19,3};
    case '/': return {1,1,2,4,8,16,16};
    case '-': return {0,0,0,31,0,0,0};
    case '+': return {0,4,4,31,4,4,0};
    case '.': return {0,0,0,0,0,6,6};
    case ':': return {0,6,6,0,6,6,0};
    case '?': return {14,17,1,2,4,0,4};
    case '<': return {0,2,4,8,4,2,0};
    case '>': return {0,8,4,2,4,8,0};
    case '=': return {0,0,31,0,31,0,0};
    case '^': return {6,9,6,0,0,0,0};
    case '!': return {4,4,4,4,4,0,4};
    default:return {};
    }
}

void Frame::text(int x,int y,std::string_view s,Index color,int scale) {
    for(size_t p=0;p<s.size();++p){
        char c=s[p];
        if(static_cast<unsigned char>(c)==0xc3&&p+1<s.size()){
            // Italian upper-case vowels with a grave accent. The accent uses the leading.
            switch(static_cast<unsigned char>(s[++p])){
            case 0x80:c='A';break;
            case 0x88:c='E';break;
            case 0x8c:c='I';break;
            case 0x92:c='O';break;
            case 0x99:c='U';break;
            default:c='?';break;
            }
            rect(x+scale,y-2*scale-1,scale,scale,color);
            rect(x+2*scale,y-scale-1,scale,scale,color);
        }
        auto rows=glyph(c);
        for(int j=0;j<7;++j) for(int i=0;i<5;++i)
            if((rows[j]>>(4-i))&1) rect(x+i*scale,y+j*scale,scale,scale,color);
        x+=6*scale;
    }
}
void Frame::centered(int x,int y,std::string_view s,Index color,int scale) {
    int chars=int(std::count_if(s.begin(),s.end(),[](unsigned char c){return (c&0xc0)!=0x80;}));
    text(x-chars*3*scale+scale/2,y,s,color,scale);
}

void Frame::sprite(const Image& image,const Camera& cam,int x,int y,bool flipped,bool small,int tilt) {
    double scale=cam.z*(small?2:1);
    if(tilt) {
        const double a=tilt*std::numbers::pi/180.;
        const double cs=std::cos(a)/scale,sn=std::sin(a)/scale;
        const int radius=int(std::ceil(std::hypot(image.w*.5,image.h)*scale));
        const int cx=cam.screenX(x),cy=cam.screenY(y);
        for(int j=std::max(0,cy-radius);j<std::min(h,cy+radius);++j) {
            for(int i=std::max(0,cx-radius);i<std::min(w,cx+radius);++i) {
                const double dx=i-cx+.5,dy=j-cy+.5;
                const int col=int(std::floor(cs*dx+sn*dy))+image.w/2;
                const int row=int(std::floor(cs*dy-sn*dx))+image.h;
                if(unsigned(col)>=unsigned(image.w)||unsigned(row)>=unsigned(image.h))continue;
                if(Index c=image.at(flipped?image.w-1-col:col,row))data[j*w+i]=c;
            }
        }
        return;
    }
    int left=cam.screenX(x)-int(std::round(image.w*scale/2));
    int bottom=cam.screenY(y);
    int right=left+int(std::round(image.w*scale)),top=bottom-int(std::round(image.h*scale));
    for(int j=std::max(0,top);j<std::min(h,bottom);++j) {
        int row=std::min(image.h-1,int((j-top+.5)/scale));
        for(int i=std::max(0,left);i<std::min(w,right);++i){
            int col=std::min(image.w-1,int((i-left+.5)/scale));
            Index c=image.at(flipped?image.w-1-col:col,row);
            if(c) data[j*w+i]=c;
        }
    }
}
}
