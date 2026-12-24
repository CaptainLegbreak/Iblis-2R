// Full primary Path.cpp1582/1606 and source-controlled CalcPath caller; ordinary collision footprint changes only.
struct Room;struct ObjectRecord{char u0[0xe0];unsigned char collision[8];};struct ObjectData{ObjectRecord*record;};struct Path{char u0[0x18];};
struct Unit;struct Dimensions{int type,cls,x,y;inline bool Matches(Unit*)const;__forceinline void Update(Unit*);};
struct Unit{int type,cls,id,mode;ObjectData*object;char u18[0x20];Path*path;char u40[0x138];Dimensions dimensions;};
Room* UNITS_GetRoom(Unit*); // 0x140237CA0
// iblis: differs actual same Unit/Room physical pointer aliases.
int SizeX(Unit*); // 0x140237600
int SizeY(Unit*); // 0x1402376B0
int Mask(Unit*); // 0x140237960
int Pattern(Unit*); // 0x140226030
// iblis: differs same Unit physical identity as matched pattern getter.
// Labelled non-original modern dimension cache boundary over actual four DWORD fields178..184; no extra storage/reads.
// Non-original real16B dimension-cache subobject boundary, same four fields and real getter calls.
inline bool Dimensions::Matches(Unit*u)const{return type==u->type&&cls==u->cls;}
__forceinline void Dimensions::Update(Unit*u){if(!Matches(u)){cls=u->cls;type=u->type;x=SizeX(u);y=SizeY(u);}}
__forceinline int CachedX(Unit*u){u->dimensions.Update(u);return u->dimensions.x;}
__forceinline int CachedY(Unit*u){u->dimensions.Update(u);return u->dimensions.y;}
// Labelled nullable pointer-value boundary, same path pointer and no additional use.
inline Path* PathOf(Unit*u){if(u->path)return u->path;return nullptr;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return *reinterpret_cast<int*>(reinterpret_cast<char*>(u->path)+0x10);default:if(auto p=PathOf(u))return *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(p)+2);return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return *reinterpret_cast<int*>(reinterpret_cast<char*>(u->path)+0x14);default:if(auto p=PathOf(u))return *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(p)+6);return 0;}}
inline int Type(Unit*u){if(u)return u->type;return 6;}
void SetPattern(Room*,int,int,int,unsigned); // 0x140264740
void SetSize(Room*,int,int,int,unsigned); // 0x140264680
// iblis: differs same actual Room pointer as independently exact collision helper.
void SetXY(Room*,int,int,unsigned,unsigned,unsigned); // 0x140264F90
// iblis: differs same actual Room pointer as independently exact rectangle collision helper.
// 0x0000000140223A00
// Non-original explicit argument snapshots preserve the observed phases of the same real getters; no extra calls/reads.
void PATH_AddCollisionFootprintForUnit(Unit*u){switch(Type(u)){case 0:case 1:{const unsigned mask=Mask(u);const int pattern=Pattern(u);const int y=Y(u);const int x=X(u);SetPattern(UNITS_GetRoom(u),x,y,pattern,mask);break;}case 2:{const unsigned mask=Mask(u);const int sy=CachedY(u);const int sx=CachedX(u);const int y=Y(u);const int x=X(u);SetXY(UNITS_GetRoom(u),x,y,sx,sy,mask);break;}default:{const unsigned mask=Mask(u);const int size=CachedX(u);const int y=Y(u);const int x=X(u);SetSize(UNITS_GetRoom(u),x,y,size,mask);break;}}}
