struct RTL_SRWLOCK{void*Ptr;};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK*);
struct Entry{char gap[0x40];int state;int tail;};
struct Rows_14014EAF0{Entry*data;unsigned long long count;};
struct MessageVector_14014EAF0
{
    void Resize(unsigned long long); // 0x000000014014EAF0
};
struct Owner{void*gap;Rows_14014EAF0 rows;char reserved[0x268-0x18];unsigned long long current;RTL_SRWLOCK lock;bool active;};
// Non-original owner view, observed rows/index/lock and lazy active-slot semantics.
// 0x000000014014E640
Entry* sub_000000014014E640(Owner*self){AcquireSRWLockExclusive(&self->lock);if(!self->rows.count)((MessageVector_14014EAF0*)(&self->rows))->Resize(8);Entry*entry;auto& tActive = self->active;
    if(tActive){entry=self->rows.data+self->current;}else{if(!self->rows.count)((MessageVector_14014EAF0*)(&self->rows))->Resize(8);entry=self->rows.data+self->current;tActive=true;entry->state=1;}ReleaseSRWLockExclusive(&self->lock);return entry;}
