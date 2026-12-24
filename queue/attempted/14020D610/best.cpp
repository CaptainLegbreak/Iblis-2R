// Full primary StatsEx2208 recursive stat-list cleanup; modern allocator pools and two child chains locally adapted.
struct List{void*unit;char gap8[0x14];int flags;char gap20[0x18];void*owner;char gap40[0x28];List*previous;char gap70[8];List*parent;char gap80[0x50];List*last;List*secondary;char gapE0[0x10];unsigned long long fullSize;char gapF8[0x10];unsigned long long modSize;};
struct Object_140B3AC60;
struct Object;
void sub_000000014020D2B0(unsigned char,void*); // 0x14020D2B0
void sub_0000000140B3AC60(Object_140B3AC60*); // 0x140B3AC60
void sub_000000014020DF10(Object*); // 0x14020DF10
void sub_0000000140B4DDE0(void*,char*); // 0x140B4DDE0
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
struct Pool_15B2CC0;struct Lock;
extern Pool_15B2CC0 g_0000000141D25A00; // 0x141D25A00
extern Pool_15B2CC0 g_0000000141D25AA0; // 0x141D25AA0
extern Lock g_0000000141D25A98; // 0x141D25A98
extern Lock g_0000000141D25B38; // 0x141D25B38
void STATLIST_FreeStatList(unsigned char,List*); // 0x14020D610
__forceinline void FreeChain(unsigned char v,List*&last){List*previous;for(List*current=last;current;current=previous){previous=current->previous;current->parent=nullptr;current->unit=nullptr;if(current->flags<0)continue;if(last==current)last=previous;STATLIST_FreeStatList(v,current);previous=last;}}
// 0x14020D610
void STATLIST_FreeStatList(unsigned char v,List*self){sub_000000014020D2B0(v,self);self->owner=nullptr;if(self->flags<0){FreeChain(v,self->last);FreeChain(v,self->secondary);self->fullSize=0;self->modSize=0;sub_000000014020DF10(reinterpret_cast<Object*>(self));AcquireSRWLockExclusive(&g_0000000141D25B38);sub_0000000140B4DDE0(&g_0000000141D25AA0,reinterpret_cast<char*>(self));ReleaseSRWLockExclusive(&g_0000000141D25B38);}else{sub_0000000140B3AC60(reinterpret_cast<Object_140B3AC60*>(self));AcquireSRWLockExclusive(&g_0000000141D25A98);sub_0000000140B4DDE0(&g_0000000141D25A00,reinterpret_cast<char*>(self));ReleaseSRWLockExclusive(&g_0000000141D25A98);}}
