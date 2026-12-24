// Non-original minimal item/player views; owner mode follows the real transformed-unit accessor.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
template<class T> __forceinline T LoadB(const T& r) { _ReadWriteBarrier(); const T n = r; _ReadWriteBarrier(); return n; }
struct ItemData{char p[0x54];unsigned char mode;};struct Unit{unsigned type;char p4[8];int mode;ItemData* data;char p18[0x28];void* transform;char p48[0x10];int transformedMode;};struct Game{char p[0x106];unsigned char version;};
void* sub_0000000140236970(Unit*); // 0x0000000140236970
// iblis: differs same unit prefix, real getter returns opaque inventory.
struct Inventory;
void sub_0000000140241890(Inventory*,Unit*); // 0x0000000140241890
int sub_000000014022ED30(Unit*,Unit*); // 0x000000014022ED30
void sub_00000001402CF510(unsigned char,Unit*,Unit*,int); // 0x00000001402CF510
inline int Mode(Unit* unit){if(unit->type<=1&&unit->transform)return unit->transformedMode;return unit->mode;}
// 0x00000001402D1B50
void sub_00000001402D1B50(Game* game,Unit* owner,Unit* item){auto inventory=(Inventory*)sub_0000000140236970(owner);if(!inventory)return;if(item&&item->type==4){auto data=LoadB(item->data);if(!data){sub_0000000140241890(inventory,item);goto nonnull;}if((unsigned char)(data->mode-11)<=1)return;}sub_0000000140241890(inventory,item);if(item){nonnull:if(Mode(item)==1)goto send;if(Mode(item)!=0)return;}if(!sub_000000014022ED30(item,owner))return;send:sub_00000001402CF510(game->version,item,owner,1);}

