#include <new>
using U64=unsigned long long;
struct StorageEntry{int id;char gap4[4];unsigned char active;char gap9;unsigned char kind;StorageEntry*next;};struct Storage{char prefix[0x68];StorageEntry*first;};
int sub_000000014023E8F0(Storage*); // 0x000000014023E8F0
struct Element_1400850D0{U64 a;};struct Array_1400850D0{Element_1400850D0*pData;U64 nCount,nCapacity:63,bNotOwned:1;};
void sub_00000001400850D0(Array_1400850D0*,U64); // 0x00000001400850D0
struct PointerArray_285B30{StorageEntry**pData;U64 nCount,nCapacity:63,bNotOwned:1;};
static inline void Reserve_285B30(PointerArray_285B30*self,U64 n){sub_00000001400850D0(reinterpret_cast<Array_1400850D0*>(self),n);}
static inline int Active_285B30(const StorageEntry*entry){if(entry->active&&entry->kind!=1)return 1;return 0;}
static inline U64 Count_285B30(Storage*source){U64 count=0;if(sub_000000014023E8F0(source)){for(auto entry=source->first;entry;entry=entry->next)count=Active_285B30(entry)?count+1:count;}return count;}
static inline void Push_285B30(PointerArray_285B30*self,StorageEntry*const&entry){U64 index=(reinterpret_cast<long long>(&entry)-reinterpret_cast<long long>(self->pData))>>3;if(self->nCount==self->nCapacity)Reserve_285B30(self,self->nCapacity+1);auto dest=self->pData+self->nCount;if(index<self->nCount)new(dest)StorageEntry*(self->pData[index]);else new(dest)StorageEntry*(entry);++self->nCount;}
// 0x000000014023EB70
PointerArray_285B30*sub_000000014023EB70(PointerArray_285B30*self,Storage*source){self->pData=nullptr;self->nCount=0;self->nCapacity=0;self->bNotOwned=0;if(sub_000000014023E8F0(source)){Reserve_285B30(self,Count_285B30(source));for(auto entry=source->first;entry;entry=entry->next){if(entry->active&&entry->kind!=1)Push_285B30(self,entry);}}return self;}
