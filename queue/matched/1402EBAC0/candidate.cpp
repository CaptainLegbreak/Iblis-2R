struct Room;struct RoomEx{char a[0x48];RoomEx*next;char a50[8];Room*room;};struct D2DrlgLevelStrc;struct D2DrlgStrc{char a[0x838];void(*automap)(Room*);char a840[0x28];D2DrlgLevelStrc*levels;char a870[8];void(*townAutomap)(int,int,int,int);};
struct Seed{unsigned low,high;};struct Rect{int x,y,width,height;};struct PresetRecord{int definition;char a4[0x28];int automap;};struct Map{int definition,picked;PresetRecord*record;};struct Preset{Map*map;int direction;};
struct D2DrlgLevelStrc{char a0[0x10];RoomEx*first;Preset*preset;int unused20;Rect coordinates;char a34[0x184];D2DrlgLevelStrc*next;char a1c0[8];D2DrlgStrc*drlg;char a1d0[0x14];Seed seed;char a1ec[0xC];int id;};
PresetRecord* GetPresetRecord(unsigned char,int); // 0x00000001402A15D0
struct Level;
struct Coord;
Map*AllocMap(unsigned char version,Level*level,int definition,const Coord*coords,Seed*seed);   // 0x00000001402EB300
RoomEx* BuildArea(unsigned char,D2DrlgLevelStrc*,Map*,int,bool); // 0x00000001402EAF30
// Modern actual byte bSingleRoom physicalslot5; all5inputs retained, ordinary primary BuildArea1934 boolean role, opaqueimplementation.
D2DrlgLevelStrc* sub_0000000140258560(unsigned char,D2DrlgStrc*,int); // 0x0000000140258560
// iblis: differs fullprimary Drlg1053 AllocLevel role and independentlyexact259190 establish actualdatasetbyte,Drlg*,levelId andLevel*return; olderItem*/void*/Owner* are weakopaqueviews. No callee implementation or clobberclaim.
void sub_0000000140258FD0(unsigned char,D2DrlgLevelStrc*); // 0x0000000140258FD0
struct D2DrlgRoomStrc;
void* sub_00000001402C9570(unsigned char,D2DrlgRoomStrc*); // 0x00000001402C9570
struct Data_1402CA680{int n0;};struct Owner_1402CA680;
Data_1402CA680* VisArray(unsigned char,Owner_1402CA680*,int); // 0x00000001402CA680
// iblis: differs matched void* context is older opaque dataset view; currentdataset byte established byexact258FD0/259190 andownCL chain. Actualreturn points at fullsource eight-intVisArray, olderData opaqueview namesonlyfirstword.
inline D2DrlgLevelStrc* GetLevel(unsigned char v,D2DrlgStrc*d,int id){for(auto l=d->levels;l;l=l->next)if(l->id==id)return l;return sub_0000000140258560(v,d,id);}
// Full primary Common/DRLG/Preset.cpp2187..2241, independentlyexact258FD0 type2dispatch. Source preset/map/level fields fromD2DrlgPresets.h24/D2DrlgMaps.h72/D2Drlg.h143; modernPresetRecord automap2C corroboratedloader2A1020/currentflow. Allsevenknownordinary APIsopaque, no protected/unknowndependency bodywork.
// 0x00000001402EBAC0
void sub_00000001402EBAC0(unsigned char v,D2DrlgLevelStrc*l){Preset*p=l->preset;PresetRecord*r=GetPresetRecord(v,l->id);Map*m=AllocMap(v, (Level*)l, r->definition, (const Coord*)&l->coordinates, &l->seed);p->map=m;if(p->direction==-1)p->direction=m->picked;else m->picked=p->direction;BuildArea(v,l,p->map,0,false);if(l->id==40||l->id==103||l->id==109){if(l->drlg->townAutomap&&m->record->automap)l->drlg->townAutomap(l->id,m->picked,l->coordinates.x+l->coordinates.width/2,l->coordinates.y+l->coordinates.height/2);}else{if(l->drlg->automap&&m->record->automap){int*vis=reinterpret_cast<int*>(VisArray(v,reinterpret_cast<Owner_1402CA680*>(l->drlg),l->id));for(int i=0;i<8;++i)if(vis[i]){auto current=GetLevel(v,l->drlg,vis[i]);if(!current->first)sub_0000000140258FD0(v,current);}for(auto room=l->first;room;room=room->next){sub_00000001402C9570(v,reinterpret_cast<D2DrlgRoomStrc*>(room));l->drlg->automap(room->room);}}}}
