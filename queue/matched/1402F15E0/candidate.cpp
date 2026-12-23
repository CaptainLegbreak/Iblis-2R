// Full primary Maze1169 ScanReplaceSpecialPreset, full helpers361/367/540/639/666. Typed actual Room/Level/Placement source, no anonymous narrowing views.
using U64=unsigned long long;
struct Preset{int id,picked;void*map;U64 flags;};struct Room{char p[0x40];Preset*preset;Room*next;};struct Level{char p[0x10];Room*first;};struct Placement{int from,to,picked,direction;};
Room* sub_00000001402F00D0(Room*,int,int); // 0x00000001402F00D0
struct Self_1402EFC30;
Self_1402EFC30* sub_00000001402EFC30(Self_1402EFC30* pSelf);   // 0x00000001402EFC30
inline int HasMap(Room*r){return !((r->preset->flags>>1)&1);}
inline Room* Set(Room*r,int id,int picked,int reset){Preset*p=r->preset;p->id=id;p->picked=picked;if(reset)p->flags&=~2ull;else p->flags|=2;return r;}
inline Room* Replace(Level*l,int from,int to,int picked,int reset){for(Room*r=l->first;r;r=r->next)if(HasMap(r)&&r->preset->id==from)return Set(r,to,picked,reset);return nullptr;}
inline Room* Fixed(Room*r,int direction,int id,int picked,int merge){Room*n=sub_00000001402F00D0(r,direction,0);if(n){if(merge)((Room*)sub_00000001402EFC30((Self_1402EFC30*)r));Set(n,id,picked,0);}return n;}
inline Room* AddSpecial(int direction,int id,int picked,Level*l){Room*r=l->first;Room*n=nullptr;while(r){if(HasMap(r)){n=Fixed(r,direction,id,picked,1);if(n)break;}r=r->next;}return n;}
// 0x00000001402F15E0
void sub_00000001402F15E0(Level*l,const Placement*p,int*direction){if(!Replace(l,p->from,p->to,p->picked,0))AddSpecial(p->direction,p->to,p->picked,l);if(direction)*direction=(*direction+1)%4;}
