// SPDX-License-Identifier: GPL-3.0-only
#include "scene.hpp"
#include "strata_b.hpp"
#include "hwangja.hpp"
#include "rail.hpp"
#include <algorithm>
#include <stdexcept>

namespace sea {
Art::Art(const fs::path& path) {
    sky=palette.load(path/"fondale.png",true);
    soil=palette.load(path/"terreno.png",true);
    coastSky=palette.load(path/"capo-rame.png",true);
    if(coastSky.w!=sky.w||coastSky.h!=sky.h||
       std::find(coastSky.data.begin(),coastSky.data.end(),0)!=coastSky.data.end())
        throw std::runtime_error("Fondale costiero non valido");
    if(sky.w!=duel::W||sky.h!=duel::H||soil.w!=sky.w||soil.h!=sky.h)
        throw std::runtime_error("Mappa di dimensioni errate");
    for(int col=0;col<soil.w;++col){
        int top=0;
        while(top<soil.h&&!soil.at(col,top)) ++top;
        base[col]=top;
    }
    const char* names[]={"ballista","napoleon","paladin",nullptr,"hwangja"};
    for(int n=0;n<5;++n) {
        if(!names[n])continue;
        auto file=std::string(names[n]);
        units[n]=palette.load(path/(file+".png"));
        mini[n]=palette.load(path/(file+"-small.png"));
        chassis[n]=palette.load(path/(file+"-base.png"));
        tubes[n]=palette.load(path/(file+"-canna.png"));
        front[n]=palette.load(path/(file+"-fronte.png"));
        miniChassis[n]=palette.load(path/(file+"-small-base.png"));
        miniTubes[n]=palette.load(path/(file+"-small-canna.png"));
        miniFront[n]=palette.load(path/(file+"-small-fronte.png"));
        if(units[n].w!=mini[n].w*2||units[n].h!=mini[n].h*2)
            throw std::runtime_error("Scale discordanti per "+file);
    }
    atlas=palette.load(path/"warwick.png");
    smallAtlas=palette.load(path/"warwick-small.png");
    stone=palette.load(path/"warwick-pietra.png");
    stoneSmall=palette.load(path/"warwick-small-pietra.png");
    if(atlas.w!=2816||atlas.h!=2880||smallAtlas.w!=1408||smallAtlas.h!=1440)
        throw std::runtime_error("Atlanti del trabucco non validi");
    trebuchet=Image(352,240);
    for(int y=0;y<240;++y)std::copy_n(&atlas.data[y*atlas.w],352,&trebuchet.data[y*352]);
}
void Art::machine(Frame& frame,const Camera& cam,const duel::Unit& u,int side,int pose) const {
        auto tile=[&](const Image& sheet){
            int w=sheet.w/8,h=sheet.h/12;
            Image cell(w,h);
            for(int y=0;y<h;++y)std::copy_n(&sheet.data[(pose/8*h+y)*sheet.w+pose%8*w],w,&cell.data[y*w]);
            return cell;
        };
        const int pitch=side?-u.pitch:u.pitch;
        auto native=tile(atlas);
        if(cam.z==1.) {frame.sprite(native,cam,u.x,u.y,side,false,pitch);return;}
        Camera centre{double(u.x),u.y-90.,1.};
        Frame source;
        source.sprite(native,centre,u.x,u.y,side,false,pitch);
        if(cam.z>1.) {
            for(int y=std::max(0,cam.screenY(u.y-300));y<std::min(Height,cam.screenY(u.y+150));++y){
                int iy=int(std::lround(cam.worldY(y)-centre.top()));
                for(int x=std::max(0,cam.screenX(u.x-300));x<std::min(Width,cam.screenX(u.x+300));++x){
                    int ix=int(std::lround(cam.worldX(x)-centre.left()));
                    if(Index color=source.at(ix,iy))frame.put(x,y,color);
                }
            }
        } else {
            for(int y=u.y-300;y<=u.y+150;++y)for(int x=u.x-300;x<=u.x+300;++x) {
                if(Index c=source.at(centre.screenX(x),centre.screenY(y)))frame.put(cam.screenX(x),cam.screenY(y),c);
            }
            frame.sprite(cam.z<.74?tile(smallAtlas):native,cam,u.x,u.y,side,cam.z<.74,pitch);
        }
    }

void Art::rock(Frame& frame,const Camera& cam,duel::Point p) const {
    auto& img=cam.z<.74?stoneSmall:stone;
    double zoom=cam.z*(cam.z<.74?2.:1.);
    int cx=cam.screenX(int(p.x)),cy=cam.screenY(int(p.y));
    int radius=int(std::ceil((img.w/2+.5)*zoom));
    for(int y=-radius;y<=radius;++y) {
        int row=img.h/2+int(std::floor((y+.5)/zoom));
        if(row<0||row>=img.h)continue;
        for(int x=-radius;x<=radius;++x){
            int col=img.w/2+int(std::floor((x+.5)/zoom));
            if(col<0||col>=img.w)continue;
            if(Index c=img.at(col,row))frame.put(cx+x,cy+y,c);
        }
    }
}

// Fixed world texture. Cache the original material map, never the moving
// surface, so scouring and repair reveal exactly the same indexed pixels.
const Image* Art::bed(const duel::Match* field,const duel::Profile& initial) const {
    if(!field||field->options.strata==duel::Strata::Off)return nullptr;
    if(deposits.w&&initial==bedSurface&&field->rock==bedRock)return &deposits;
    if(!deposits.w)deposits=Image(duel::W,duel::H);
    bedSurface=initial;
    bedRock=field->rock;
    for(int x=0;x<duel::W;++x){
        const int seam=711+int(5.*std::sin(x*.057)+2.5*std::cos(x*.19)+1.5*std::cos(x*.57));
        for(int y=initial[x];y<duel::H;++y){
            const int depth=y-initial[x];
            int row=y;
            if(base[x]!=initial[x]&&y<seam)
                row=depth<17?base[x]+depth:y+170;
            // A transparent fleck in the original turf must not show sky
            // inside solid ground. Borrow the first painted texel below.
            while(row<soil.h&&!soil.at(x,row))++row;
            const auto ink=row<soil.h?soil.at(x,row):Index(122);
            deposits.data[y*duel::W+x]=strata_art::texel(ink,x,y,depth,duel::material(*field,x,y));
        }
    }
    return &deposits;
}
void Art::land(Frame& f,const Camera& cam,const duel::Profile& ground,const duel::Profile& initial,bool coast,const duel::Match* field) const {
    const Image* section=bed(field,initial);
    const Image& backdrop=coast?coastSky:sky;
    // All coordinates sample pixel centres. The sky is independent of the height map.
    std::array<int,Width> xs,seams;
    for(int i=0;i<Width;++i) {
        int x=xs[i]=int(cam.worldX(i+.5));
        seams[i]=711+int(5.*std::sin(x*.057)+2.5*std::cos(x*.19)+1.5*std::cos(x*.57));
    }
    for(int j=0;j<Height;++j) {
        const int row=int(cam.worldY(j+.5));
        auto dst=&f.data[j*Width];
        auto bg=&backdrop.data[row*backdrop.w];
        for(int i=0;i<Width;++i) {
            int x=xs[i];
            Index pixel=bg[x];
            if(section&&row>=ground[x])pixel=section->at(x,row);
            else if(row>=ground[x]) {
                // Only the turf bends with the contour. Pull the outcrop from a fixed
                // bedrock layer so that cliffs keep their native texture and grain.
                int sourceY=row;
                if(base[x]!=initial[x]&&row<seams[i]) {
                    if(row-initial[x]<17)sourceY=row+base[x]-initial[x];
                    else sourceY=row+170;
                }
                if(Index c=soil.at(x,sourceY)) pixel=c;
            }
            dst[i]=pixel;
        }
    }
}
void Art::piece(Frame& f,const Camera& cam,const duel::Unit& u,int side) const {
    if(u.piece==duel::Piece::Trebuchet)return machine(f,cam,u,side,0);
    bool small=cam.z<.74;
    int n=int(u.piece);
    const auto& sprite=small?mini[n]:units[n];
    const bool mirrored=(side==1)!=(u.piece==duel::Piece::Paladin);
    f.sprite(sprite,cam,u.x,u.y,mirrored,small,side?-u.pitch:u.pitch);
}
void Art::preview(Frame& f,const duel::Match& match,int x0,int y0,bool coast) const {
    const Image& backdrop=coast?coastSky:sky;
    const Image* section=bed(&match,match.ground);
    // At 3:1 this strip covers both deployment zones as well as the new contours.
    constexpr int w=480, h=78;
    f.rect(x0-1,y0-1,w+2,h+2,Black);
    // Keep the same world strip when the preview moves within a menu.
    const Camera strip{duel::W*.5+(Width/2-x0-w/2)*3.,600.+(Height/2-y0-h/2)*3.,1./3.};
    for(int py=y0;py<y0+h;++py) {
        int row=int(strip.worldY(py+.5));
        for(int px=x0;px<x0+w;++px) {
            int col=int(strip.worldX(px+.5));
            int top=match.ground[col];
            int sampleY=row;
            if(base[col]!=top&&row<710) sampleY=row-top<17?row+base[col]-top:row+170;
            auto c=row>=top?(section?section->at(col,row):soil.at(col,sampleY)):backdrop.at(col,row);
            f.put(px,py,c?c:backdrop.at(col,row));
        }
    }
    for(int i=0;i<2;++i)piece(f,strip,match.units[i],i);
}

void Art::armed(Frame& f,const Camera& cam,const duel::Unit& u,int side,int angle,double recoil,int ms) const {
    if(u.piece==duel::Piece::Trebuchet)return machine(f,cam,u,side,0);
    if(cam.z==1.)return layers(f,cam,u,side,angle,recoil,ms);
    // Rotate once in the native grid. A zoomed view must show exactly the
    // texel that took the hit, even at a fractional camera position.
    const Camera native{double(u.x),double(u.y)-50.,1.};
    Frame pose;
    layers(pose,native,u,side,angle,recoil,ms);
    constexpr int extent=200;
    const int left=u.x-extent,top=u.y-extent;
    if(cam.z>1.) {
        const int right=std::min(Width,cam.screenX(u.x+extent));
        const int bottom=std::min(Height,cam.screenY(u.y+extent));
        for(int y=std::max(0,cam.screenY(top));y<bottom;++y) {
            const int iy=int(std::lround(cam.worldY(y)-native.top()));
            for(int x=std::max(0,cam.screenX(left));x<right;++x) {
                const int ix=int(std::lround(cam.worldX(x)-native.left()));
                if(Index c=pose.at(ix,iy))f.put(x,y,c);
            }
        }
        return;
    }
    // Preserve thin silhouettes when several world pixels project onto the
    // same screen pixel. The independently drawn layers supply the detail.
    for(int y=top;y<u.y+extent;++y) {
        const int iy=native.screenY(y);
        const int sy=cam.screenY(y);
        if(unsigned(sy)>=Height)continue;
        for(int x=left;x<u.x+extent;++x) {
            if(Index c=pose.at(native.screenX(x),iy))f.put(cam.screenX(x),sy,c);
        }
    }
    layers(f,cam,u,side,angle,recoil,ms);
}

void Art::layers(Frame& f,const Camera& cam,const duel::Unit& u,int side,int angle,double recoil,int ms) const {
    // Both sets of hand-drawn layers use the same physical pivot. The
    // carriage follows the slope, while the barrel keeps its elevation.
    const bool small=cam.z<.74;
    const int n=int(u.piece);
    if(unsigned(n)>=units.size())throw std::runtime_error("Indice pezzo non valido");
    const bool west=u.piece==duel::Piece::Paladin;
    const bool mirrored=(side==1)!=west;
    const auto& image=small?miniTubes[n]:tubes[n];
    const auto axis=duel::barrel(u.piece);
    const int sign=side==0?1:-1;
    constexpr int miniX[]={39,41,54,0,25},miniY[]={16,15,24,0,17};
    const int px=small?miniX[n]:image.w/2+(west?-1:1)*axis.pivotX;
    const int py=small?miniY[n]:image.h+axis.pivotY;
    const double largePose[]={std::atan2(19.,58.),std::atan2(20.,59.),std::atan2(35.,105.),0.,std::atan2(22.,91.)};
    const double tinyPose[]={std::atan2(9.,29.),std::atan2(10.,30.),std::atan2(18.,52.),0.,std::atan2(11.,45.)};
    const double* pose=small?tinyPose:largePose;
    const double scale=small?cam.z*2:cam.z;
    const double theta=angle*3.141592653589793/180.0;
    const double cs=std::cos(theta-pose[n]),sn=std::sin(theta-pose[n]);
    const auto p=duel::pivot(u,side);
    // The bronze follows the current elevation. Only the cheeks move along
    // the slope. The contact patch stays fixed on both sides of the valley.
    const bool sled=u.piece==duel::Piece::Hwangja;
    const auto offset=sled?animation::recoilAt(ms,small):animation::Kick{};
    const double factor=small?2.:1.;
    const double back=sled?factor*(cs*offset.dx+sn*offset.dy):-recoil*std::cos(theta);
    const double rise=sled?factor*(cs*offset.dy-sn*offset.dx):recoil*std::sin(theta);
    const int cx=cam.screenX(u.x)+int(std::lround((p.x-u.x+sign*back)*cam.z));
    const int cy=cam.screenY(u.y)+int(std::lround((p.y-u.y+rise)*cam.z));
    const int bottom=u.pitch?Height:cam.screenY(u.y);
    const duel::Rail rail(side,u.pitch,cam.z);
    const int ox=cam.screenX(u.x),oy=cam.screenY(u.y);
    const int r=int(std::ceil((axis.length+16)*cam.z));
    f.sprite(small?miniChassis[n]:chassis[n],cam,u.x,u.y,mirrored,small,sign*u.pitch);
    // Map destination pixels back into the original pixel grid. Never blend palette entries.
    for(int y=std::max(0,cy-r);y<std::min({Height,bottom,cy+r});++y){
        for(int x=std::max(0,cx-r);x<std::min(Width,cx+r);++x){
            double dx=(x-cx)*sign/scale,dy=(y-cy)/scale;
            int ix=px+int(std::round((cs*dx-sn*dy)*(west?-1:1)));
            int iy=py+int(std::round(sn*dx+cs*dy));
            if(unsigned(ix)>=unsigned(image.w)||unsigned(iy)>=unsigned(image.h)) continue;
            if(sled&&ix<px&&rail.hides(x-ox,y-oy))continue;
            if(Index color=image.at(ix,iy)) f.put(x,y,color);
        }
    }
    const double slope=u.pitch*3.141592653589793/180.0;
    const int fx=u.x+sign*int(std::lround(factor*offset.front*std::cos(slope)));
    const int fy=u.y+int(std::lround(factor*offset.front*std::sin(slope)));
    f.sprite(small?miniFront[n]:front[n],cam,fx,fy,mirrored,small,sign*u.pitch);
}
}
