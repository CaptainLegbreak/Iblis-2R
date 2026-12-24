struct RTL_SRWLOCK{void*Ptr;};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK*);
struct Entry{char gap[0x40];int state;int tail;};
struct sub_0000000140C0B500_Array{Entry*data;unsigned long long count;};
struct MessageVector_140064B70
{
    void Resize(unsigned long long); // 0x0000000140064B70
};
struct Owner{void*gap;sub_0000000140C0B500_Array rows;char reserved[0x2f8-0x18];unsigned long long current;RTL_SRWLOCK lock;bool active;};
// Non-original owner view, observed rows/index/lock and lazy active-slot semantics.
// 0x0000000140064020
Entry* sub_0000000140064020(Owner*self){AcquireSRWLockExclusive(&self->lock);if(!self->rows.count)((MessageVector_140064B70*)(&self->rows))->Resize(10);Entry*entry;auto& tActive = self->active;
    if(tActive){entry=self->rows.data+self->current;}else{if(!self->rows.count)((MessageVector_140064B70*)(&self->rows))->Resize(10);entry=self->rows.data+self->current;tActive=true;entry->state=1;}ReleaseSRWLockExclusive(&self->lock);return entry;}
