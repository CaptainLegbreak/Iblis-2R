
## 2r-lanes0709-esk (esk), 2026-12-16 19:51:37

Identified actual PATH_SetFootprintCollisionMask, Codex00648C30 / D2MOO Path.cpp. Exact original coordinate pair is unsigned-short X/Y, cached across reset/set. Faithful direct Codex shape185 vs183B: original first room intoR10 before coordinate loads, early setup R8D/EDX and oldmaskECX before unit-type branch; candidate roomRCX, loads oldmaskEAX separately per branch and does argument moves afterward. Second set phase shape matches. Explicit cached room+old mask182B but different registers; int locals versus short-pair, direct or returned coordinate pair, inline reset wrapper185 unchanged. Avoid volatile/padding. Source preserved below; tool best may be cached182B variant.

```cpp
struct Room_140263330;
struct Unit {int type;};
struct DynamicPath {unsigned short pad00,x,pad04,y;char pad08[0x18];Room_140263330* room;char pad28[0x18];Unit* unit;char pad48[0x10];int unitSize,pattern,footprintMask;};
void sub_0000000140264910(Room_140263330*,int,int,int,int); // 0x0000000140264910
void sub_00000001402649E0(Room_140263330*,int,int,int,int); // 0x00000001402649E0
void sub_0000000140264680(Room_140263330*,int,int,int,int); // 0x0000000140264680
void sub_0000000140264740(Room_140263330*,int,int,int,int); // 0x0000000140264740
struct D2PathPointStrc {unsigned short X,Y;};
inline D2PathPointStrc GetCoords(DynamicPath* p){return {p->x,p->y};}
inline void ResetFootprint(DynamicPath* path,int x,int y){if(path->room){if(path->unit&&path->unit->type==3)sub_0000000140264910(path->room,x,y,path->unitSize,path->footprintMask);else sub_00000001402649E0(path->room,x,y,path->pattern,path->footprintMask);}}
// PATH_SetFootprintCollisionMask, Codex00648C30.
// 0x0000000140225D80
void sub_0000000140225D80(DynamicPath* path,int mask){D2PathPointStrc point=GetCoords(path);ResetFootprint(path,point.X,point.Y);path->footprintMask=mask;if(path->room){if(path->unit&&path->unit->type==3)sub_0000000140264680(path->room,point.X,point.Y,path->unitSize,mask);else sub_0000000140264740(path->room,point.X,point.Y,path->pattern,mask);}}

```
