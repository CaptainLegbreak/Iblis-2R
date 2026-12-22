#include "D2Assert.h"
#define MAXV(a,b) ((a)>(b)?(a):(b))
#define MINV(a,b) ((a)<(b)?(a):(b))
struct Path{char a[0xBC];unsigned char distance,maxDistance;};struct MissileData{char a[0x10];short totalFrames;float currentTime;};
struct D2UnitStrc{int type,id;char a8[8];MissileData*data;char a18[0x20];Path*path;char a40[0x28];short animSpeed;char a6A[0x153];unsigned char version;};
struct Record_1401B7560{char a[0x190];int calc;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
struct Record_1400DD730;
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
struct MissileRow{char a[0x60];int param1;char b[0x13C];unsigned char animLength;};
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct Registry_14028B4C0;
Registry_14028B4C0* Events();   // 0x000000014028B4C0
void Notify(char*,D2UnitStrc*const*); // 0x1400780C0
// iblis: differs same established generic notification API; actualpayload one Unit pointer, exactly as verified1C5740.
__forceinline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline int Id(D2UnitStrc*u){if(!u)return -1;return u->id;}
__forceinline Path*GetPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
__forceinline void Distance(Path*p,unsigned char value){if(p){if(value>=0x4D)value=0x4D;p->maxDistance=value;p->distance=value;}}
__forceinline int Type(D2UnitStrc*u){if(!u)return 6;return u->type;}

__forceinline void Animation(D2UnitStrc*u,int speed){u->animSpeed=MINV(MAXV(speed,0),0x7FFF);auto signal=((char*)Events())+0x168;D2UnitStrc*event=u;Notify(signal,&event);}
__forceinline void Total(D2UnitStrc*u,int frames){if(u&&Type(u)==3&&u->data){frames=MINV(MAXV(frames,-32768),32767);u->data->totalFrames=static_cast<short>(frames);}}
__forceinline void Current(D2UnitStrc*u,int frames){if(u&&Type(u)==3&&u->data)u->data->currentTime=static_cast<float>(frames*40);}
// Full primary Unknown_004DF4B0.cpp705 UpdateInfernoAnimation +actual Common setters. Modern local current-frame storage is float(frame*40) atdata14 (classic short), sourceexplicitversiondelta.
// 0x1401C3130
int sub_00000001401C3130(D2UnitStrc*u,D2UnitStrc*missile,int id,int level){auto version=Version(u);auto row=sub_000000014006CD90(version,id);if(!row)return 0;auto info=reinterpret_cast<MissileRow*>(sub_00000001400DD730(version,Id(missile)));if(!info)return 0;int frame=sub_00000001402C1610(version,reinterpret_cast<Object_1402019A0*>(u),row->calc,id,level);if(frame<=0)frame=info->param1+level-1;frame=MINV(MAXV(frame,1),255);Distance(GetPath(missile),static_cast<unsigned char>(frame));Animation(missile,(info->animLength<<8)/frame);Total(missile,frame);Current(missile,frame);return 1;}




