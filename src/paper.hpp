#pragma once
#include "celestial.hpp"

// A punched sheet is constructed in physical coordinates. Trace the zero
// contour of the coverage grid, then extrude every cut, including the holes.
struct Die {
    int width,height;
    float px,ox,oy;
    vector<unsigned char> field;
    CGContextRef b;
    Die(float x1,float y1,float x2,float y2,float density):px(density),ox(x1),oy(y1){
        width=ceilf(px*(x2-x1));height=ceilf(px*(y2-y1));field.resize(width*height);
        CGColorSpaceRef space=CGColorSpaceCreateDeviceGray();
        b=CGBitmapContextCreate(field.data(),width,height,8,width,space,kCGImageAlphaNone);CFRelease(space);
        CGContextScaleCTM(b,px,px);CGContextTranslateCTM(b,-ox,-oy);
        CGContextSetLineJoin(b,kCGLineJoinRound);CGContextSetLineCap(b,kCGLineCapRound);ink(true);
    }
    Die(const Die&)=delete;
    ~Die(){CFRelease(b);}
    void save(){CGContextSaveGState(b);}
    void restore(){CGContextRestoreGState(b);}
    void origin(float x,float y,float a=0,float s=1){CGContextTranslateCTM(b,x,y);CGContextRotateCTM(b,a);CGContextScaleCTM(b,s,s);}
    void ink(bool paint){CGContextSetGrayFillColor(b,paint,1);CGContextSetGrayStrokeColor(b,paint,1);}
    void move(float x,float y){CGContextMoveToPoint(b,x,y);}
    void to(float x,float y){CGContextAddLineToPoint(b,x,y);}
    void arc(float x,float y,float r,float a,float z,bool reverse=false){CGContextAddArc(b,x,y,r,a,z,reverse);}
    void curve(float x0,float y0,float x1,float y1,float x,float y){CGContextAddCurveToPoint(b,x0,y0,x1,y1,x,y);}
    void fill(){CGContextClosePath(b);CGContextFillPath(b);}
    void stroke(float w,bool closed=false){CGContextSetLineWidth(b,w);if(closed)CGContextClosePath(b);CGContextStrokePath(b);}
    void rect(float x,float y,float w,float h){CGContextFillRect(b,CGRectMake(x,y,w,h));}
    void oval(float x,float y,float rx,float ry,float theta=0){
        save();origin(x,y,theta);CGContextFillEllipseInRect(b,CGRectMake(-rx,-ry,rx*2,ry*2));restore();
    }
    void dot(float x,float y,float r){oval(x,y,r,r);}
    void ann(float x,float y,float r,float w){CGContextSetLineWidth(b,w);CGContextStrokeEllipseInRect(b,CGRectMake(x-r,y-r,2*r,2*r));}
    void leaf(float x,float y,float w,float h,float a){
        save();origin(x,y,a);move(0,-h);curve(-1.34*w,-h*.26,-1.25*w,h*.55,0,h);curve(w*1.24,.42*h,w*1.29,-.25*h,0,-h);fill();restore();
    }
    void flower(float x,float y,float r,int count=5,float angle=0){
        dot(x,y,.207*r);
        for(int i=0;i<count;i++){
            float h=angle+tau*i/count;
            oval(x+.64f*r*cosf(h),y+.64f*r*sinf(h),.363f*r,1.48f*r/count,h);
        }
    }
    void rays(float x,float y,float r0,float r1,int count,float wd,float phase=0){
        for(int i=0;i<count;i++){
            float a=phase+tau*i/count,ds=(r1+r0)*.5f;
            leaf(x+ds*cosf(a),y+ds*sinf(a),wd,(r1-r0)*.5f,a-PI*.5f);
        }
    }
    void spiral(float x,float y,float r,float a,float turns,float w,float flip=1){
        for(int j=0;j<=70;j++){float u=j/70.f,k=a+u*tau*turns,rad=r*(1-.919f*u);
            float px=x+rad*cosf(k),py=y+flip*rad*sinf(k);if(!j)move(px,py);else to(px,py);}
        stroke(w);
    }
    void dots(float x,float y,float r,float size,int count,float phase=0){
        for(int i=0;i<count;i++){float a=phase+tau*i/count;dot(x+cosf(a)*r,y+sinf(a)*r,size);}
    }
    void mesh(Mesh m,float thick,float bevel=.0029f){
        CGContextFlush(b);
        auto uv=[](F a){return v(a.x*.49f,a.y*.49f,1,0);};
        auto face=[&](F a,F b,F c,F d){
            unsigned idx=m->vert.size();
            m->vert.push_back({a,Z,uv(a)});m->vert.push_back({b,Z,uv(b)});m->vert.push_back({c,Z,uv(c)});m->vert.push_back({d,Z,uv(d)});
            quad(m,idx,idx+1,idx+2,idx+3);
            if(thick>0){
                for(F g:{a,b,c,d})m->vert.push_back({g-Z*thick,-Z,uv(g)});
                quad(m,idx+4,idx+5,idx+6,idx+7);
            }
        };
        auto sides=[&](F a,F b){
            if(thick<=0||length_squared(a-b)<1.e-13f)return;
            F n=unit(cross(b-a,Z));
            F p=a+n*bevel-Z*bevel,q=b+n*bevel-Z*bevel;
            F e=a+n*bevel-Z*thick,f=b+n*bevel-Z*thick;
            auto wall=[&](F a,F b,F c,F d,F norm){
                unsigned idx=m->vert.size();for(F g:{a,b,c,d})m->vert.push_back({g,norm,uv(g)});
                quad(m,idx,idx+1,idx+2,idx+3);
            };
            wall(a,b,q,p,unit(n+Z));wall(p,q,f,e,n);
        };
        float dx=1.f/px;
        for(int j=0;j<height-1;j++){
            const uint8_t *lo=field.data()+(height-1-j)*width,*hi=lo-width;
            auto full=[&](int x){return lo[x]>127&&hi[x]>127;};
            float y=oy+(j+.5f)*dx;
            int i=0;
            while(i<width-1){
                float x=ox+(i+.5f)*dx;
                if(full(i)&&full(i+1)){
                    while(i<width-1&&full(i+1))i++;
                    float r=ox+(i+.5f)*dx;
                    face(f(x,y,0),f(r,y,0),f(r,y+dx,0),f(x,y+dx,0));
                    continue;
                }
                float h[]={lo[i]-127.5f,lo[i+1]-127.5f,hi[i+1]-127.5f,hi[i]-127.5f};
                i++;
                if(h[0]<0&&h[1]<0&&h[2]<0&&h[3]<0)continue;
                F pt[]={f(x,y,0),f(x+dx,y,0),f(x+dx,y+dx,0),f(x,y+dx,0)};
                F poly[8],a={},b0={};int cnt=0;
                for(int k=0;k<4;k++){
                    int l=(k+1)%4;
                    if(h[k]>0)poly[cnt++]=pt[k];
                    if((h[k]>0)!=(h[l]>0)){
                        F q=mix3(pt[k],pt[l],h[k]/(h[k]-h[l]));
                        poly[cnt++]=q;if(h[k]>0)a=q;else b0=q;
                    }
                }
                unsigned idx=m->vert.size();for(int k=0;k<cnt;k++)m->vert.push_back({poly[k],Z,uv(poly[k])});
                for(int k=1;k<cnt-1;k++)tri(m,idx,idx+k,idx+k+1);
                sides(a,b0);
            }
        }
    }
};
template<typename G> inline Mesh sheet(string name,F dim,float density,G cut,float thickness=.036f){
    return repo.cached("paper-"+name,[&](Mesh m){
        Die d(-dim.x,-dim.y,dim.x,dim.y,density);
        cut(d);d.mesh(m,thickness,std::min(.65f/density,thickness*.19f));
    });
}
const Paint lacquer(0xa30917,Paper,.64,.04),rouge(0xd5191c,Paper,.59,.033),scarlet(0xfc3523,Paper,.56,.08),claret(0x630516,Paper,.64),verm(0xeb481e,Paper,.61);
const Paint foil(0xffc863,Ore,.308,.57,.225),rice(0xffe3ad,Paper,.53,.046,.08);
inline void cut(M tr,Mesh shape,Paint faceColor,Paint border,float spread=.015f){
    shape->add(tr,faceColor);
    if(spread>0)shape->add(tr*T(0,0,-.031)*S(1+spread,1+spread,1),border);
}
inline void profileRam(M tr,float rhythm,float running,float nod,float look,float variant=0){
    // The profile puppet is entirely articulated from cut-card pieces.
    static Mesh body=sheet("fleece",f(1.38,1.21,0),313,[](Die&d){
        d.oval(0,0,1.069,.721,-.039);
        for(int i=0;i<13;i++){
            float a=tau*i/13;
            d.dot(.946*cosf(a),.554*sinf(a),.262f+.038f*sinf(i*2.68f));
        }
        d.move(.17,.37);d.curve(.68,.62,.79,.92,.83,1.09);d.to(1.26,.814);d.curve(1.146,.551,1.379,.126,1.009,-.244);d.fill();
        d.ink(false);
        d.flower(-.146,.024,.319);
        d.ann(-.146,.024,.374,.021f);
        d.rays(-.146,.024,.408,.628,16,.047,.102);
        d.dots(-.146,.024,.638,.018,16);
        for(int i:{1,-1}){
            float x=i==1?.724f:-.885f;
            d.spiral(x,.027,.23,.94,1.57,.029,i);
            d.leaf(x,.368,.078,.169,-i*.56f);
            d.leaf(x,-.331,.076,.136,i*.7f);
            d.dot(x+.231f*i,.17,.052);
        }
        for(int k=0;k<17;k++){
            float a=tau*k/17;
            d.dot(1.086*cosf(a),.716*sinf(a),.026);
        }
    });
    static Mesh face=sheet("cheek",f(.972,.836,0),384,[](Die&d){
        d.move(-.66,.24);d.curve(-.53,.776,.38,.722,.548,.183);d.curve(.69,-.09,1.052,-.221,.823,-.41);
        d.curve(.619,-.619,.502,-.697,.137,-.652);d.curve(-.471,-.628,-.826,-.226,-.66,.24);d.fill();
        d.ink(false);d.oval(.297,.01,.147,.115,.08f);
        d.move(.093,.142);d.curve(.196,.229,.389,.221,.481,.116);d.stroke(.031);
        d.dot(.731,-.277,.037);
        d.move(.62,-.332);d.curve(.757,-.449,.837,-.37,.863,-.322);d.stroke(.039);
        d.flower(.047,-.353,.151,5,.34);
        for(int j=0;j<6;j++)d.leaf(-.281f-j*.059f,.209-.089*j,.028,.093,-.71f);
    });
    static Mesh horn=sheet("scroll-horn",f(1.08,1.08,0),348,[](Die&d){
        d.move(.483,.007);d.curve(.684,.84,-.606,1.016,-.835,.266);
        d.curve(-1.051,-.422,-.034,-.719,.066,-.141);d.curve(.089,.178,-.28,.194,-.395,.022);
        d.curve(-.313,.074,-.155,-.083,-.319,-.193);d.curve(-.521,-.332,-.827,.071,-.492,.309);
        d.curve(-.221,.523,.108,.264,.083,-.049);d.fill();
        d.ink(false);
        for(int j=0;j<10;j++){
            float a=(.02f+j*.069f)*PI;
            d.leaf(-.12f+.494f*cosf(a),.1f+.46f*sinf(a),.018f,.123f-.005f*j,-.5f*PI+a);
        }
    });
    static Mesh ear=sheet("flap",f(.577,.232,0),337,[](Die&d){
        d.leaf(0,0,.204,.548,.5f*PI);d.ink(false);d.leaf(0,.004,.082,.329,.5f*PI);
    });
    static Mesh thigh=sheet("thigh",f(.42,.52,0),256,[](Die&d){
        d.oval(0,.06,.227,.348,.04);d.rect(-.131,-.33,.254,.41);d.dot(0,-.32,.135);
        d.ink(false);d.leaf(.01,.04,.049,.196,.49);
    });
    static Mesh shin=sheet("shin",f(.36,.53,0),288,[](Die&d){
        d.move(-.142,.281);d.to(.141,.267);d.to(.107,-.142);d.to(.295,-.318);
        d.to(.259,-.417);d.to(-.16,-.417);d.to(-.142,.158);d.fill();d.dot(0,.266,.141);
        d.ink(false);d.dot(0,.249,.049);d.rect(-.108,-.201,.213,.036);
    });
    Paint col=variant==0?rouge:variant<1.5f?lacquer:verm;
    Paint giltCut=variant<1.5f?foil:rice;
    float w=rhythm*tau,t=scene.t;
    float bob=-.141f*running*sinf(w+.84f)-.123f*nod+.041f*cosf(2*t+variant);
    M a=tr*T(0,1.54f+bob,0)*RZ(.061f*running*cosf(w)-.058f*nod);
    M tail=a*T(-1.106,.348,-.031)*RZ(-.741+.276f*sinf(3.9f*t))*S(.44f);
    cut(tail,horn,col,giltCut,.047);
    for(int j=0;j<4;j++){
        float side=j<2?1:-1,sign=j%2?1:-1;
        float phase=w+(sign>0?2.89f:0)+(side>0?1.42f:0);
        M pivot=a*T(side*.678f,-.301f,sign*.076f)*RZ(side*.099f+.488f*running*sinf(phase));
        Paint dye=sign>0?col:claret;
        M bottom=pivot*T(0,-.654f,0);
        cut(pivot*T(0,-.23f,-.048f),thigh,dye,giltCut,.038);
        float step=std::max(0.f,cosf(phase))*running;
        cut(bottom*RZ(-.83f*step+sign*.133f)*T(0,-.241,.01),shin,dye,foil,.046);
        orb(bottom,f(0,.006,.03),.05,foil,14);
    }
    cut(a*T(0,0,.061),body,col,giltCut,.024);
    ring(a*T(-.146,.024,.077),.376,.013,foil,58,7);
    M head=a*T(.97,.714,.131)*RZ(.061f*running*sinf(w)-.715f*nod+.136f*look)*T(.176,.128,0);
    cut(head*T(-.535,.142,-.08)*RZ(.382+look*.24f),ear,col,giltCut,.048);
    cut(head,face,col,giltCut,.037);
    cut(head*T(-.178,.323,.055)*RZ(.022f),horn,giltCut,claret,.035);
    orb(head,f(.366,.022,.031),.082,claret,16);orb(head,f(.396,.052,.096),.021,rice,12);
    M bell=a*T(1.065,.201,.12)*RZ(.24f*sinf(t*5.9f+variant));
    pole(bell,zero,-Y*.245,.018,gilt,7);orb(bell,f(0,-.302,.05),.114f,gilt,24);
    ring(bell*T(0,-.303,.051)*RX(PI*.5f),.114,.014,rice,29,6);
}

