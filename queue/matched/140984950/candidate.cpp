#include <intrin.h>
#include <algorithm>
struct _RTL_SRWLOCK{void* Ptr;};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct Record{int second,first,third,unknown;};
struct Owner{void*prefix;_RTL_SRWLOCK lock;char gap10[0x1D080];Record*data;unsigned long long size;};
inline Record* End(Owner*self){return self->data+self->size;}
// 0x0000000140984950
bool sub_0000000140984950(Owner*self,int first,int second,int third){AcquireSRWLockExclusive(&self->lock);auto found=std::find_if(self->data,End(self),[=](const Record&r){return r.first==first&&r.second==second&&r.third==third;});// non-original: publication boundary retains actual final live bounds snapshot.
_ReadWriteBarrier();bool result=found!=End(self);ReleaseSRWLockExclusive(&self->lock);return result;}


