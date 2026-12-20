// Full primary StatsEx2208 recursive stat-list cleanup; modern allocator pools and two child chains locally adapted.
struct List{void*unit;char gap8[0x14];int flags;char gap20[0x18];void*owner;char gap40[0x28];List*previous;char gap70[8];List*parent;char gap80[0x50];List*last;List*secondary;char gapE0[0x10];unsigned long long fullSize;char gapF8[0x10];unsigned long long modSize;};
struct Object_1402535D0;
struct Object;
void sub_0000000140252850(unsigned char,void*); // 0x140252850
void sub_00000001402535D0(Object_1402535D0*); // 0x1402535D0
void sub_0000000140253D60(Object*); // 0x140253D60
void sub_0000000140BC8180(void*,char*); // 0x140BC8180
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
struct Pool_15B2CC0;struct Lock;
extern Pool_15B2CC0 g_0000000141E14C80; // 0x141E14C80
extern Pool_15B2CC0 g_0000000141E14D20; // 0x141E14D20
extern Lock g_0000000141E14D18; // 0x141E14D18
extern Lock g_0000000141E14DB8; // 0x141E14DB8
void STATLIST_FreeStatList(unsigned char,List*); // 0x140253270
__forceinline void FreeChain(unsigned char v,List*&last){List*previous;for(List*current=last;current;current=previous){previous=current->previous;current->parent=nullptr;current->unit=nullptr;if(current->flags<0)continue;if(last==current)last=previous;STATLIST_FreeStatList(v,current);previous=last;}}
// 0x140253270
void STATLIST_FreeStatList(unsigned char v,List*self){sub_0000000140252850(v,self);self->owner=nullptr;if(self->flags<0){FreeChain(v,self->last);FreeChain(v,self->secondary);self->fullSize=0;self->modSize=0;sub_0000000140253D60(reinterpret_cast<Object*>(self));AcquireSRWLockExclusive(&g_0000000141E14DB8);sub_0000000140BC8180(&g_0000000141E14D20,reinterpret_cast<char*>(self));ReleaseSRWLockExclusive(&g_0000000141E14DB8);}else{sub_00000001402535D0(reinterpret_cast<Object_1402535D0*>(self));AcquireSRWLockExclusive(&g_0000000141E14D18);sub_0000000140BC8180(&g_0000000141E14C80,reinterpret_cast<char*>(self));ReleaseSRWLockExclusive(&g_0000000141E14D18);}}
