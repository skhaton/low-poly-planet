#pragma once
#include "sphere.h"
#include "forward_kinematics.h"
#include "cube.h"
#include "per_face_normals.h"
#include "icosahedron.h"
#include <Eigen/Geometry>
#include <algorithm>
#include <cmath>
#include <vector>
#include <iostream>
namespace tiny {
using Eigen::Vector3f; using Eigen::MatrixXd; using Eigen::MatrixXi;
struct Vertex {float p[3],n[3],c[3];};
static GLuint vao=0,vbo=0,program=0,bg=0;
static std::vector<Vertex> vertices, planeRest;
static size_t asteroidBegin=0;
static size_t planeBegin=0, propBegin=0, planeEnd=0;
static Eigen::Affine3d orbitRest=Eigen::Affine3d::Identity(), propRest=Eigen::Affine3d::Identity();
static double flightAngle=0, propAngle=0, previousTime=0, flightSpeed=1;
static bool spinProp=true;
static void updateFlight(double seconds){
 double dt=std::max(0.0,seconds-previousTime); previousTime=seconds;
 flightAngle=std::fmod(flightAngle+dt*24.0*flightSpeed,360.0);
 if(spinProp) propAngle=std::fmod(propAngle+dt*720.0,360.0);
 Skeleton rig;
 rig.emplace_back(-1,-1,orbitRest,1.0);
 rig.emplace_back(0,-1,propRest,.1);
 
 rig[0].xzx = Eigen::Vector3d(flightAngle, 0, 0);

 rig[1].xzx=Eigen::Vector3d(propAngle,0,0);
 std::vector<Eigen::Affine3d,Eigen::aligned_allocator<Eigen::Affine3d>> T;
 forward_kinematics(rig,T);
 for(size_t i=planeBegin;i<planeEnd;++i){
  const Vertex& src=planeRest[i-planeBegin]; Vertex& dst=vertices[i];
  const Eigen::Affine3d& t=T[i<propBegin?0:1];
  Eigen::Vector3d p(src.p[0],src.p[1],src.p[2]),n(src.n[0],src.n[1],src.n[2]);
  p=t*p; n=t.linear()*n;
  for(int j=0;j<3;++j){dst.p[j]=float(p[j]);dst.n[j]=float(n[j]);}
 }
 glBindBuffer(GL_ARRAY_BUFFER,vbo);
 glBufferSubData(GL_ARRAY_BUFFER,planeBegin*sizeof(Vertex),(planeEnd-planeBegin)*sizeof(Vertex),vertices.data()+planeBegin);
 glBindBuffer(GL_ARRAY_BUFFER,0);
}


static GLuint shadowFbo=0,shadowTex=0,shadowProgram=0;
static const int SHADOW_SIZE=2048;
static const float PI=3.14159265f;
static void emit(Vector3f a,Vector3f b,Vector3f c,Vector3f n,Vector3f col){
 for(const auto& p: {a,b,c}) {Vertex v; for(int k=0;k<3;++k){v.p[k]=p[k];v.n[k]=n[k];v.c[k]=col[k];}vertices.push_back(v);}
}
static void triangle(Vector3f a,Vector3f b,Vector3f c,Vector3f col,Vector3f outward){Vector3f n=(b-a).cross(c-a);if(n.squaredNorm()<1e-12f)return;n.normalize();if(n.dot(outward)<0)n=-n;emit(a,b,c,n,col);}
static void mesh(const MatrixXd& v,const MatrixXi& f,const Eigen::Affine3f& t,Vector3f col){
 MatrixXd w(v.rows(),3);for(int i=0;i<v.rows();++i){Vector3f p=v.row(i).transpose().cast<float>();Vector3f q=t*p;w.row(i)=q.cast<double>().transpose();}
 MatrixXi tri(f.rows()*(f.cols()-2),3);int k=0;for(int i=0;i<f.rows();++i)for(int j=1;j<f.cols()-1;++j)tri.row(k++)<<f(i,0),f(i,j),f(i,j+1);
 MatrixXd normals;per_face_normals(w,tri,normals);
 for(int i=0;i<tri.rows();++i){Vector3f a=w.row(tri(i,0)).transpose().cast<float>(),b=w.row(tri(i,1)).transpose().cast<float>(),c=w.row(tri(i,2)).transpose().cast<float>();Vector3f n=normals.row(i).transpose().cast<float>();if(!n.allFinite()||n.squaredNorm()<.1f)continue;if(n.dot((a+b+c)/3.f-t.translation())<0)n=-n;emit(a,b,c,n,col);}
}
static Eigen::Affine3f transform(Vector3f p,Vector3f up,Vector3f s){Eigen::Affine3f t=Eigen::Affine3f::Identity();t.translate(p);t.rotate(Eigen::Quaternionf::FromTwoVectors(Vector3f::UnitY(),up));t.scale(s);return t;}
static Eigen::Affine3f part(const Eigen::Affine3f& base,Vector3f p,Vector3f s){Eigen::Affine3f t=base*Eigen::Translation3f(p);t.scale(s);return t;}
struct Face{Vector3f a,b,c;};static std::vector<Face> land;
static void subdiv(Vector3f a,Vector3f b,Vector3f c,int level,std::vector<Face>& out){if(!level){out.push_back({a,b,c});return;}Vector3f ab=(a+b).normalized(),bc=(b+c).normalized(),ca=(c+a).normalized();subdiv(a,ab,ca,level-1,out);subdiv(ab,b,bc,level-1,out);subdiv(ca,bc,c,level-1,out);subdiv(ab,bc,ca,level-1,out);}
// Broad connected land regions framing a large front-facing ocean.
static bool is_land(Vector3f p){
 float x=p.x(),y=p.y(),z=p.z();
 if(z<.0f)return std::sin(3*x+2*y)*std::cos(4*z-y)>.02f;
 return (y>.52f+.15f*x && x<.76f) || (x>.64f+.13f*y) || (y<-.39f+.15f*x && x<.12f && y>-.79f) || (x<-.78f && y>-.35f);
}
static GLuint shader(GLenum kind,const char* src){GLuint id=glCreateShader(kind);glShaderSource(id,1,&src,nullptr);glCompileShader(id);GLint ok;glGetShaderiv(id,GL_COMPILE_STATUS,&ok);if(!ok){char log[4096];glGetShaderInfoLog(id,4096,nullptr,log);std::cerr<<log<<std::endl;}return id;}
static GLuint link(const char* vs,const char* fs){GLuint a=shader(GL_VERTEX_SHADER,vs),b=shader(GL_FRAGMENT_SHADER,fs),p=glCreateProgram();glAttachShader(p,a);glAttachShader(p,b);glLinkProgram(p);GLint ok;glGetProgramiv(p,GL_LINK_STATUS,&ok);if(!ok){char log[4096];glGetProgramInfoLog(p,4096,nullptr,log);std::cerr<<log<<std::endl;}glDeleteShader(a);glDeleteShader(b);return p;}
static void init(){
 if(program)return;
 MatrixXd iv,sv,cv,uv,nv;MatrixXi iff,sf,cf,uf,nf;icosahedron(iv,iff);sphere(7,4,sv,sf,uv,uf,nv,nf);cube(cv,cf,uv,uf,nv,nf);cv.array()-=.5;
 std::vector<Face> faces;for(int i=0;i<iff.rows();++i){Vector3f a=iv.row(iff(i,0)).transpose().cast<float>(),b=iv.row(iff(i,1)).transpose().cast<float>(),c=iv.row(iff(i,2)).transpose().cast<float>();subdiv(a,b,c,2,faces);}
 for(const auto& f:faces){Vector3f d=(f.a+f.b+f.c).normalized();Vector3f water(.38f,.65f,.80f);water*=.95f+.05f*d.y();triangle(f.a,f.b,f.c,water,d);if(!is_land(d))continue;land.push_back(f);float r=1.075f;Vector3f col(.66f,.82f,.57f);col*=.96f+.07f*d.y();triangle(r*f.a,r*f.b,r*f.c,col,d);}
 // Extrude only boundary edges. The adjoining land faces share identical top vertices.
 for(const auto& f:land){Vector3f a[3]={f.a,f.b,f.c};for(int k=0;k<3;++k){Vector3f u=a[k],v=a[(k+1)%3];bool shared=false;for(const auto& g:land){Vector3f b[3]={g.a,g.b,g.c};int matches=0;for(int j=0;j<3;++j)if((b[j]-u).norm()<1e-5f||(b[j]-v).norm()<1e-5f)++matches;if(matches==2 && (&f!=&g)){shared=true;break;}}if(shared)continue;Vector3f d=(u+v).normalized()-(f.a+f.b+f.c).normalized();Vector3f col(.36f,.58f,.43f);triangle(u,v,1.075f*v,col,d);triangle(u,1.075f*v,1.075f*u,col,d);}}
 MatrixXd cone(7,3);MatrixXi cf2(6,3);cone.row(0)<<0,1,0;for(int i=0;i<6;++i){float a=i*2*PI/6;cone.row(i+1)<<std::cos(a),0,std::sin(a);cf2.row(i)<<0,i+1,(i+1)%6+1;}
 // Pick actual raised triangles nearest hand-composed positions, not a separate noise map.
 std::vector<int> used;auto site=[&](Vector3f target)->Vector3f{target.normalize();int best=-1;float score=-2;for(int i=0;i<(int)land.size();++i){if(std::find(used.begin(),used.end(),i)!=used.end())continue;Vector3f d=(land[i].a+land[i].b+land[i].c).normalized();float s=d.dot(target);if(s>score){score=s;best=i;}}if(best<0)return target;used.push_back(best);return (land[best].a+land[best].b+land[best].c)*(1.075f/3.f);};

 // MINI_WORLD_LANDMARKS_V1: original procedural geometry, A6 cube/sphere meshes.
 // Each landmark has a local frame whose Y axis points away from Earth.
 auto boxPart=[&](const Eigen::Affine3f& base,Vector3f p,Vector3f size,Vector3f color){mesh(cv,cf,part(base,p,size),color);};
 auto ballPart=[&](const Eigen::Affine3f& base,Vector3f p,Vector3f size,Vector3f color){mesh(sv,sf,part(base,p,size),color);};
 auto beam=[&](const Eigen::Affine3f& base,Vector3f a,Vector3f b,float width,Vector3f color){
   Vector3f delta=b-a; Eigen::Affine3f t=base*Eigen::Translation3f((a+b)*.5f);
   t.rotate(Eigen::Quaternionf::FromTwoVectors(Vector3f::UnitY(),delta.normalized()));
   t.scale(Vector3f(width,delta.norm(),width));mesh(cv,cf,t,color);
 };
 auto frame=[&](Vector3f p)->Eigen::Affine3f{return transform(p,p.normalized(),Vector3f::Ones());};
 // Eiffel Tower: four tapered legs, lattice braces, decks and spire.
 {
   Eigen::Affine3f t=frame(site(Vector3f(-.68f,.64f,.70f)));
   Vector3f iron(.36f,.29f,.23f),trim(.54f,.43f,.30f);
   boxPart(t,Vector3f(0,.009f,0),Vector3f(.22f,.018f,.22f),Vector3f(.66f,.65f,.55f));
   float h[]={.018f,.105f,.19f,.30f,.39f};float w[]={.093f,.060f,.037f,.017f,.008f};
   for(int k=0;k<4;++k){
     for(int x:{-1,1})for(int z:{-1,1})beam(t,Vector3f(x*w[k],h[k],z*w[k]),Vector3f(x*w[k+1],h[k+1],z*w[k+1]),.012f,iron);
     for(int sign:{-1,1}){beam(t,Vector3f(-w[k],h[k],sign*w[k]),Vector3f(w[k+1],h[k+1],sign*w[k+1]),.006f,trim);beam(t,Vector3f(w[k],h[k],sign*w[k]),Vector3f(-w[k+1],h[k+1],sign*w[k+1]),.006f,trim);beam(t,Vector3f(sign*w[k],h[k],-w[k]),Vector3f(sign*w[k+1],h[k+1],w[k+1]),.006f,trim);}
   }
   for(int k:{1,2,4})boxPart(t,Vector3f(0,h[k],0),Vector3f(2*w[k]+.028f,.015f,2*w[k]+.028f),iron);
   beam(t,Vector3f(0,.39f,0),Vector3f(0,.46f,0),.009f,trim);
 }
 // Statue of Liberty: stepped stone pedestal, robe, crown, tablet and raised torch.
 {
   Eigen::Affine3f t=frame(site(Vector3f(-.85f,.08f,.52f)));
   Vector3f stone(.65f,.62f,.51f),jade(.32f,.65f,.56f),dark(.23f,.48f,.41f),gold(.95f,.70f,.24f);
   boxPart(t,Vector3f(0,.018f,0),Vector3f(.16f,.036f,.16f),stone);
   boxPart(t,Vector3f(0,.077f,0),Vector3f(.105f,.10f,.105f),stone);
   boxPart(t,Vector3f(0,.132f,0),Vector3f(.13f,.023f,.13f),stone);
   ballPart(t,Vector3f(0,.215f,0),Vector3f(.049f,.095f,.039f),jade);
   ballPart(t,Vector3f(0,.307f,0),Vector3f(.031f,.039f,.030f),jade);
   for(int i=0;i<7;++i){float a=i*2*PI/7;beam(t,Vector3f(.028f*std::cos(a),.329f,.028f*std::sin(a)),Vector3f(.057f*std::cos(a),.357f,.057f*std::sin(a)),.007f,dark);}
   beam(t,Vector3f(.035f,.264f,0),Vector3f(.069f,.35f,0),.026f,jade);
   beam(t,Vector3f(.069f,.35f,0),Vector3f(.075f,.414f,0),.019f,jade);
   boxPart(t,Vector3f(.075f,.425f,0),Vector3f(.031f,.027f,.031f),dark);
   ballPart(t,Vector3f(.075f,.452f,0),Vector3f(.022f,.036f,.022f),gold);
   beam(t,Vector3f(-.035f,.265f,0),Vector3f(-.040f,.21f,.038f),.026f,jade);
   boxPart(t,Vector3f(-.032f,.23f,.054f),Vector3f(.049f,.071f,.016f),dark);
 }
 // Taj Mahal: marble plinth, central dome, four minarets and arched-door suggestion.
 {
   Eigen::Affine3f t=frame(site(Vector3f(.78f,.18f,.60f)));
   Vector3f marble(.94f,.90f,.81f),cream(.85f,.82f,.72f),door(.30f,.36f,.38f);
   boxPart(t,Vector3f(0,.014f,0),Vector3f(.25f,.028f,.24f),cream);
   boxPart(t,Vector3f(0,.085f,0),Vector3f(.16f,.12f,.14f),marble);
   ballPart(t,Vector3f(0,.166f,0),Vector3f(.079f,.083f,.079f),marble);
   beam(t,Vector3f(0,.22f,0),Vector3f(0,.269f,0),.009f,cream);
   for(int x:{-1,1})for(int z:{-1,1}){
      boxPart(t,Vector3f(x*.101f,.103f,z*.097f),Vector3f(.025f,.15f,.025f),marble);
      boxPart(t,Vector3f(x*.101f,.179f,z*.097f),Vector3f(.035f,.018f,.035f),cream);
      ballPart(t,Vector3f(x*.101f,.197f,z*.097f),Vector3f(.021f,.024f,.021f),marble);
   }
   boxPart(t,Vector3f(0,.077f,.071f),Vector3f(.039f,.066f,.004f),door);
   ballPart(t,Vector3f(0,.11f,.073f),Vector3f(.019f,.021f,.003f),door);
 }
 // Snow-capped mountains: separate rock and snow triangular faces.
 for(int i=0;i<3;++i){
   Vector3f p=site(Vector3f(.02f+.15f*i,.83f,.48f));Eigen::Affine3f t=frame(p);
   float r=.085f+.012f*(i%2),h=.16f+.035f*i;
   Vector3f peak=t*Vector3f(.012f,h,0);
   for(int j=0;j<5;++j){float a=j*2*PI/5,b=(j+1)*2*PI/5;
     Vector3f u=t*Vector3f(r*std::cos(a),-.008f,r*std::sin(a)),v=t*Vector3f(r*std::cos(b),-.008f,r*std::sin(b));
     Vector3f su=u+(peak-u)*(.62f+.06f*(j%2)),svv=v+(peak-v)*(.62f+.06f*((j+1)%2));
     Vector3f outward=(u+v)*.5f-p;
     triangle(u,v,svv,Vector3f(.43f,.45f,.43f),outward);triangle(u,svv,su,Vector3f(.43f,.45f,.43f),outward);triangle(su,svv,peak,Vector3f(.94f,.96f,.98f),outward);
   }
 }
 auto tree=[&](Vector3f p,float s,Vector3f color){Vector3f d=p.normalized();mesh(cv,cf,transform(p+d*.045f*s,d,Vector3f(.025f,.10f,.025f)*s),Vector3f(.38f,.25f,.15f));mesh(cone,cf2,transform(p+d*.065f*s,d,Vector3f(.063f,.19f,.063f)*s),color);};
 auto house=[&](Vector3f p,Vector3f color){Vector3f d=p.normalized();mesh(cv,cf,transform(p+d*.045f,d,Vector3f(.095f,.10f,.09f)),color);mesh(cone,cf2,transform(p+d*.095f,d,Vector3f(.077f,.065f,.077f)),Vector3f(.52f,.25f,.16f));};
 for(int i=0;i<5;++i)tree(site(Vector3f(-.36f+.16f*i,.87f,.26f)),.85f+ .07f*(i%3),Vector3f(.18f,.34f,.22f));
 for(int i=0;i<3;++i)tree(site(Vector3f(.73f,.55f-.17f*i,.45f)),.9f,Vector3f(.25f,.39f,.27f));
 house(site(Vector3f(-.32f,-.49f,.8f)),Vector3f(.83f,.60f,.31f));house(site(Vector3f(-.12f,-.62f,.76f)),Vector3f(.72f,.47f,.24f));tree(site(Vector3f(-.40f,-.70f,.50f)),.85f,Vector3f(.22f,.39f,.22f));
 for(int i=0;i<12;++i){float a=i*2.399963f;tree(site(Vector3f(std::cos(a),std::sin(a),-.9f)),.7f,Vector3f(.17f,.33f,.22f));}
 // Small settlements and mixed forests placed on actual land faces.
 auto blockTree=[&](Vector3f p,float s){Vector3f d=p.normalized();mesh(cv,cf,transform(p+d*.045f*s,d,Vector3f(.025f,.09f,.025f)*s),Vector3f(.40f,.27f,.16f));mesh(cv,cf,transform(p+d*.12f*s,d,Vector3f(.12f,.12f,.11f)*s),Vector3f(.32f,.57f,.30f));};
 auto building=[&](Vector3f p,float height,Vector3f col){Vector3f d=p.normalized();Eigen::Affine3f base=transform(p,d,Vector3f::Ones());mesh(cv,cf,part(base,Vector3f(0,height*.5f,0),Vector3f(.075f,height,.073f)),col);mesh(cv,cf,part(base,Vector3f(0,height+.009f,0),Vector3f(.083f,.018f,.081f)),Vector3f(.48f,.31f,.21f));for(int i=0;i<2;++i)mesh(cv,cf,part(base,Vector3f(0,height*(.28f+.35f*i),.038f),Vector3f(.035f,.022f,.004f)),Vector3f(.24f,.37f,.40f));};
 for(int i=0;i<3;++i)tree(site(Vector3f(-.80f,.55f-.13f*i,.27f)),.80f+.10f*i,Vector3f(.60f,.29f,.16f));
 for(int i=0;i<3;++i)blockTree(site(Vector3f(-.92f,-.16f-.15f*i,.32f)),.85f);
 for(int i=0;i<3;++i)building(site(Vector3f(.86f,.52f-.10f*i,.18f)),.11f+.035f*(i%2),Vector3f(.70f,.43f,.25f));
 for(int i=0;i<2;++i)building(site(Vector3f(-.22f+.13f*i,-.52f,.81f)),.11f+.025f*i,Vector3f(.82f,.65f,.36f));
 for(int i=0;i<3;++i)blockTree(site(Vector3f(.83f,-.43f-.12f*i,.32f)),.80f);
 // Irregular cloud clusters using the original Assignment 6 sphere mesh.
 // Irregular triangular cloud puffs, with different orientations and sizes.
 auto cloud=[&](Vector3f p,float angle,float scale,int variant){Eigen::Affine3f t=Eigen::Affine3f::Identity();t.translate(p);t.rotate(Eigen::AngleAxisf(angle,Vector3f::UnitZ()));float sizes[]={.14f,.23f,.16f,.105f};Vector3f offsets[]={Vector3f(-.24f,-.015f,0),Vector3f(-.015f,.045f,.02f),Vector3f(.22f,-.045f,-.015f),Vector3f(.12f,.13f,-.09f)};for(int i=0;i<(variant%2?4:3);++i){float s=sizes[i]*scale;Eigen::Affine3f q=t*Eigen::Translation3f(offsets[i]*scale);q.rotate(Eigen::AngleAxisf(.38f*i+.24f*variant,Vector3f(1,.4f,.7f).normalized()));q.scale(Vector3f(s,s*.96f,s));mesh(iv,iff,q,Vector3f(.89f,.94f,.97f));}};
 cloud(Vector3f(.18f,1.37f,.10f),-.15f,1.07f,0);cloud(Vector3f(-1.66f,-.24f,.15f),1.26f,1.18f,1);cloud(Vector3f(1.39f,.57f,.12f),-1.04f,1.04f,3);cloud(Vector3f(1.53f,-.57f,-.20f),-1.08f,1.10f,1);cloud(Vector3f(1.02f,-1.52f,.05f),.51f,1.10f,3);
 // Faceted yellow-green moon, upper left, matching the composition.
 mesh(iv,iff,transform(Vector3f(-1.48f,1.25f,.05f),Vector3f::UnitY(),Vector3f(.32f,.32f,.32f)),Vector3f(.76f,.77f,.79f));
 // Airplane: local X points toward nose, wings span local Y; front-facing diagonal pose.
 planeBegin=vertices.size();
 Eigen::Affine3f plane=Eigen::Affine3f::Identity();plane.translate(Vector3f(.40f,-.27f,1.13f).normalized()*1.35f);plane.rotate(Eigen::AngleAxisf(2.15f,Vector3f::UnitZ()));plane.rotate(Eigen::AngleAxisf(.20f,Vector3f::UnitX()));plane.scale(1.15f);
 Vector3f silver(.71f,.76f,.80f),blue(.16f,.25f,.37f),glass(.25f,.39f,.48f);
 mesh(sv,sf,part(plane,Vector3f(0,0,0),Vector3f(.23f,.055f,.048f)),silver);
 mesh(cv,cf,part(plane,Vector3f(.02f,0,0),Vector3f(.085f,.48f,.024f)),blue);
 for(float s:{-1.f,1.f})mesh(cv,cf,part(plane,Vector3f(.02f,s*.21f,.013f),Vector3f(.083f,.035f,.008f)),silver);
 mesh(cv,cf,part(plane,Vector3f(-.18f,0,.005f),Vector3f(.065f,.19f,.023f)),blue);
 mesh(cv,cf,part(plane,Vector3f(-.18f,0,.055f),Vector3f(.06f,.018f,.095f)),blue);
 mesh(sv,sf,part(plane,Vector3f(.09f,0,.04f),Vector3f(.085f,.038f,.025f)),glass);
 propBegin=vertices.size();
 mesh(cv,cf,part(plane,Vector3f(.24f,0,0),Vector3f(.015f,.15f,.015f)),silver);
 planeEnd=vertices.size();
 planeRest.assign(vertices.begin()+planeBegin,vertices.begin()+planeEnd);
 Eigen::Vector3d radial0=plane.translation().cast<double>().normalized();
 Eigen::Vector3d nose=plane.linear().col(0).cast<double>().normalized();
 // Restore the original forward orbital direction
 Eigen::Vector3d axis = radial0.cross(nose).normalized();
 orbitRest.linear()=Eigen::Quaterniond::FromTwoVectors(Eigen::Vector3d::UnitX(),axis).toRotationMatrix();
 propRest.linear()=Eigen::Quaterniond::FromTwoVectors(Eigen::Vector3d::UnitX(),nose).toRotationMatrix();
 Vector3f hub=plane*Vector3f(.24f,0,0); propRest.translation()=hub.cast<double>();
 // Small sailboat: local Z is radial up; local X points toward the bow.
 Vector3f radial=Vector3f(-.065f,.32f,.945f).normalized();
 Vector3f bow(.67f,-.74f,0);
 bow=(bow-radial*bow.dot(radial)).normalized();
 Vector3f across=radial.cross(bow).normalized();
 Eigen::Affine3f boat=Eigen::Affine3f::Identity();
 boat.linear().col(0)=bow; boat.linear().col(1)=across; boat.linear().col(2)=radial;
 boat.translation()=radial*1.025f;
 Vector3f hullColor(.28f,.17f,.10f), deckColor(.62f,.45f,.26f);
 Vector3f cabinColor(.92f,.93f,.90f), roofColor(.25f,.38f,.55f);
 Vector3f mastColor(.50f,.36f,.22f), sailColor(.95f,.95f,.92f);
 // A6 sphere and cube meshes form the wooden hull, deck, cabin and mast.
 mesh(sv,sf,part(boat,Vector3f(0,0,0),Vector3f(.16f,.055f,.038f)),hullColor);
 mesh(sv,sf,part(boat,Vector3f(0,0,.025f),Vector3f(.149f,.049f,.012f)),deckColor);
 mesh(cv,cf,part(boat,Vector3f(-.075f,0,.045f),Vector3f(.065f,.062f,.045f)),cabinColor);
 mesh(cv,cf,part(boat,Vector3f(-.075f,0,.071f),Vector3f(.075f,.072f,.012f)),roofColor);
 mesh(cv,cf,part(boat,Vector3f(.005f,0,.119f),Vector3f(.009f,.009f,.19f)),mastColor);
 // Two triangular sails with opposite normals so both sides are lit correctly.
 auto sail=[&](Vector3f a,Vector3f b,Vector3f c,Vector3f col){
   Vector3f A=boat*a,B=boat*b,C=boat*c;
   triangle(A,B,C,col,-across);
   triangle(A+across*.0015f,C+across*.0015f,B+across*.0015f,col,across);
 };
 sail(Vector3f(.009f,0,.205f),Vector3f(.009f,0,.083f),Vector3f(-.105f,0,.083f),sailColor);
 sail(Vector3f(.021f,0,.183f),Vector3f(.021f,0,.061f),Vector3f(.133f,0,.061f),Vector3f(.83f,.88f,.91f));

 // DISTANT_ASTEROID_FIELD_V1: A6-style irregular triangle meshes.
 // Keep the inner world clear; reveal rocks as the camera zooms out.
 asteroidBegin=vertices.size();
 for(int i=0;i<30;++i){
   float a=i*2.39996323f+.21f;
   float ring=6.2f+float(i%5)*2.45f; // ASTEROID_SPACING_V2
   float depth=1.6f*std::sin(i*1.71f);
   Vector3f center(ring*std::cos(a),ring*std::sin(a),depth);
   float size=.18f+.055f*float((i*7)%9);
   MatrixXd rock=iv;
   // Distort shared vertices consistently to make an irregular solid rock.
   for(int j=0;j<rock.rows();++j){
     float bump=.72f+.48f*(.5f+.5f*std::sin(j*2.37f+i*1.91f));
     rock.row(j)*=bump;
   }
   Eigen::Affine3f t=Eigen::Affine3f::Identity();
   t.translate(center);
   t.rotate(Eigen::AngleAxisf(.37f*i,Vector3f(.4f,1.f,.7f).normalized()));
   t.scale(Vector3f(size,size*(.70f+.12f*(i%4)),size*(.82f+.10f*(i%3))));
   Vector3f rockColor;
   if(i%3==0)rockColor=Vector3f(.49f,.43f,.38f);
   else if(i%3==1)rockColor=Vector3f(.48f,.51f,.55f);
   else rockColor=Vector3f(.35f,.37f,.40f);
   mesh(rock,iff,t,rockColor);
 }

 // FOREGROUND_ASTEROIDS_V1: A6 irregular meshes, rendered by A5 shaders.
 // Appended after asteroidBegin so rocks stay outside the planet shadow pass.
 auto foregroundRock=[&](Vector3f center,float size,Vector3f color,int seed){
   MatrixXd rock=iv;
   for(int j=0;j<rock.rows();++j){
     float bump=.76f+.46f*(.5f+.5f*std::sin(j*2.37f+seed*1.91f));
     rock.row(j)*=bump;
   }
   Eigen::Affine3f t=Eigen::Affine3f::Identity();
   t.translate(center);
   t.rotate(Eigen::AngleAxisf(.43f*seed,Vector3f(.4f,1.f,.7f).normalized()));
   t.scale(Vector3f(size,size*.82f,size*1.08f));
   mesh(rock,iff,t,color);
 };
 foregroundRock(Vector3f(-3.65f, 1.40f,1.65f),.24f,Vector3f(.46f,.43f,.40f),31);
 foregroundRock(Vector3f( 3.80f,1.85f,1.55f),.20f,Vector3f(.48f,.41f,.34f),32);
 foregroundRock(Vector3f(-3.55f,-2.10f,1.80f),.27f,Vector3f(.39f,.42f,.46f),33);
 foregroundRock(Vector3f( 3.85f,-2.25f,1.90f),.23f,Vector3f(.43f,.44f,.45f),34);
 program=link(R"GLSL(#version 410 core
layout(location=0) in vec3 p;layout(location=1) in vec3 n;layout(location=2) in vec3 c;uniform mat4 view,proj,lightVP;out vec3 N,C;out vec4 shadowPos;
void main(){gl_Position=proj*view*vec4(p,1);N=mat3(view)*n;C=c;shadowPos=lightVP*vec4(p,1);})GLSL",R"GLSL(#version 410 core
in vec3 N,C;in vec4 shadowPos;out vec4 color;uniform sampler2D shadowMap;uniform bool asteroidPass;
float visibility(float d){
 vec3 q=shadowPos.xyz/shadowPos.w*.5+.5;
 if(any(lessThan(q,vec3(0)))||any(greaterThan(q,vec3(1))))return 1.;
 float bias=max(.00020,.0060*(1.0-d));float sum=0.0;
 vec2 texel=1./vec2(textureSize(shadowMap,0));
 for(int x=-1;x<=1;++x)for(int y=-1;y<=1;++y)
 sum+=float(q.z-bias<=texture(shadowMap,q.xy+vec2(x,y)*texel).r);
 return sum/9.;
}
void main(){vec3 n=normalize(N);float d=max(dot(n,normalize(vec3(-.65,.8,1.15))),0);float fill=max(dot(n,normalize(vec3(.6,-.3,.5))),0);float vis=asteroidPass?1.0:visibility(d);vec3 lit=C*(.27+.68*d*vis+.05*fill);lit+=C*vec3(.015,.035,.065)*(1.-d*vis);color=vec4(lit,1);})GLSL");
 bg=link(R"GLSL(#version 410 core
out vec2 uv;void main(){vec2 p=vec2((gl_VertexID==1)?3.0:-1.0,(gl_VertexID==2)?3.0:-1.0);uv=p;gl_Position=vec4(p,0,1);})GLSL",R"GLSL(#version 410 core
in vec2 uv;out vec4 color;
float hash(vec2 p){return fract(sin(dot(p,vec2(127.1,311.7)))*43758.5453);}
void main(){float glow=exp(-3.0*dot(uv-vec2(-.08,.06),uv-vec2(-.08,.06)));float left=clamp((1-uv.x)*.5,0,1);vec3 c=mix(vec3(.065,.10,.16),vec3(.19,.20,.22),left*.75)+glow*vec3(.035,.105,.165);vec2 grid=gl_FragCoord.xy/38.;vec2 cell=floor(grid);vec2 f=fract(grid);
 float h=hash(cell);vec2 center=vec2(.15)+.7*vec2(hash(cell+17.),hash(cell+53.));
 float dist=length((f-center)*38.);float star=(1.-smoothstep(.45,1.65,dist))*step(.76,h);
 c=mix(c,vec3(.94,.97,1.),star*(.48+.42*h));color=vec4(c,1);})GLSL");
 shadowProgram=link(R"GLSL(#version 410 core
layout(location=0) in vec3 p;uniform mat4 lightVP;void main(){gl_Position=lightVP*vec4(p,1);})GLSL",R"GLSL(#version 410 core
void main(){})GLSL");
 glGenFramebuffers(1,&shadowFbo);glGenTextures(1,&shadowTex);glBindTexture(GL_TEXTURE_2D,shadowTex);
 glTexImage2D(GL_TEXTURE_2D,0,GL_DEPTH_COMPONENT24,SHADOW_SIZE,SHADOW_SIZE,0,GL_DEPTH_COMPONENT,GL_FLOAT,nullptr);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
 glBindFramebuffer(GL_FRAMEBUFFER,shadowFbo);glFramebufferTexture2D(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_TEXTURE_2D,shadowTex,0);glDrawBuffer(GL_NONE);glReadBuffer(GL_NONE);
 if(glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE)std::cerr<<"Shadow framebuffer incomplete"<<std::endl;
 glBindFramebuffer(GL_FRAMEBUFFER,0);glBindTexture(GL_TEXTURE_2D,0);
 glGenVertexArrays(1,&vao);glBindVertexArray(vao);glGenBuffers(1,&vbo);glBindBuffer(GL_ARRAY_BUFFER,vbo);glBufferData(GL_ARRAY_BUFFER,vertices.size()*sizeof(Vertex),vertices.data(),GL_DYNAMIC_DRAW);for(int i=0;i<3;++i){glEnableVertexAttribArray(i);glVertexAttribPointer(i,3,GL_FLOAT,GL_FALSE,sizeof(Vertex),(void*)(i*3*sizeof(float)));}glBindVertexArray(0);
}
static void background(){GLboolean depth=glIsEnabled(GL_DEPTH_TEST),cull=glIsEnabled(GL_CULL_FACE);glDisable(GL_DEPTH_TEST);glDisable(GL_CULL_FACE);glDepthMask(GL_FALSE);glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);glUseProgram(bg);glBindVertexArray(vao);glDrawArrays(GL_TRIANGLES,0,3);glBindVertexArray(0);glDepthMask(GL_TRUE);if(depth)glEnable(GL_DEPTH_TEST);if(cull)glEnable(GL_CULL_FACE);}
static void draw(const Eigen::Matrix4f& view,const Eigen::Matrix4f& proj){
 // Directional light in world coordinates, matching the camera-space shader light.
 Vector3f L=(view.block<3,3>(0,0).transpose()*Vector3f(-.65f,.8f,1.15f)).normalized();
 Vector3f R=Vector3f::UnitY().cross(L);if(R.squaredNorm()<.001f)R=Vector3f::UnitX().cross(L);R.normalize();Vector3f U=L.cross(R).normalized();
 Eigen::Matrix4f lightVP=Eigen::Matrix4f::Identity();lightVP.block<1,3>(0,0)=R.transpose()/2.5f;lightVP.block<1,3>(1,0)=U.transpose()/2.5f;lightVP.block<1,3>(2,0)=-L.transpose()/3.f;
 GLint vp[4],oldFbo,oldPoly[2];glGetIntegerv(GL_VIEWPORT,vp);glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING,&oldFbo);glGetIntegerv(GL_POLYGON_MODE,oldPoly);
 GLboolean cull=glIsEnabled(GL_CULL_FACE);glDisable(GL_CULL_FACE);glBindFramebuffer(GL_DRAW_FRAMEBUFFER,shadowFbo);glViewport(0,0,SHADOW_SIZE,SHADOW_SIZE);glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);glClear(GL_DEPTH_BUFFER_BIT);

glEnable(GL_POLYGON_OFFSET_FILL);
glPolygonOffset(2.0f, 4.0f);
glDisable(GL_POLYGON_OFFSET_FILL);

glUseProgram(shadowProgram);glUniformMatrix4fv(glGetUniformLocation(shadowProgram,"lightVP"),1,GL_FALSE,lightVP.data());glBindVertexArray(vao);glDrawArrays(GL_TRIANGLES,0,(GLsizei)asteroidBegin);glBindVertexArray(0);
 glBindFramebuffer(GL_DRAW_FRAMEBUFFER,oldFbo);glViewport(vp[0],vp[1],vp[2],vp[3]);glPolygonMode(GL_FRONT_AND_BACK,oldPoly[0]);if(cull)glEnable(GL_CULL_FACE);
 glUseProgram(program);glUniformMatrix4fv(glGetUniformLocation(program,"lightVP"),1,GL_FALSE,lightVP.data());glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,shadowTex);glUniform1i(glGetUniformLocation(program,"shadowMap"),0);glUniformMatrix4fv(glGetUniformLocation(program,"view"),1,GL_FALSE,view.data());glUniformMatrix4fv(glGetUniformLocation(program,"proj"),1,GL_FALSE,proj.data());GLboolean c=glIsEnabled(GL_CULL_FACE);glDisable(GL_CULL_FACE);glBindVertexArray(vao);glUniform1i(glGetUniformLocation(program,"asteroidPass"),0);
 glDrawArrays(GL_TRIANGLES,0,(GLsizei)asteroidBegin);
 glUniform1i(glGetUniformLocation(program,"asteroidPass"),1);
 glDrawArrays(GL_TRIANGLES,(GLint)asteroidBegin,(GLsizei)(vertices.size()-asteroidBegin));
 glUniform1i(glGetUniformLocation(program,"asteroidPass"),0);glBindVertexArray(0);if(c)glEnable(GL_CULL_FACE);}
}