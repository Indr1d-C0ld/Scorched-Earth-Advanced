// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "camera.hpp"
#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

namespace sea {
namespace fs=std::filesystem;
using Index=std::uint8_t;
using RGB=std::uint32_t;
struct Image {
    int w,h;
    std::vector<Index> data;
    Image(int width=0,int height=0):w(width),h(height),data(size_t(w)*h){}
    Index at(int x,int y) const {return data[y*w+x];}
};

enum Ink : Index {
    Black=224,Midnight,Navy,Steel,Lake,Lilac,Silver,White,
    Umber,Bronze,Oak,Copper,Amber,Gold,Cream,Ivory,
    Pine,Surf,Teal,Ice,Maroon,Rust,Tomato,Orange,
    Soot,Smoke,Ash,Pearl,Red,Sun,Flash,Glow
};
struct Palette {
    std::array<RGB,256> rgba{};
    int nWorld=0,nUnits=0;
    Palette();
    Image load(const fs::path& path,bool world=false);
};
struct Frame : Image {
    Frame():Image(Width,Height){}
    void save(const fs::path& path,const Palette&) const;
    void put(int x,int y,Index color) {
        if(unsigned(x)<Width && unsigned(y)<Height) data[y*w+x]=color;
    }
    void rect(int x,int y,int width,int height,Index color);
    void line(int x,int y,int x2,int y2,Index color);
    void disc(int x,int y,int radius,Index color);
    void panel(int x,int y,int width,int height);
    void text(int x,int y,std::string_view message,Index color=Ivory,int scale=2);
    void centered(int x,int y,std::string_view message,Index color=Ivory,int scale=2);
    void sprite(const Image& sprite,const Camera& cam,int x,int y,bool flipped,bool small,int tilt=0);
};
}
