struct RTL_SRWLOCK{void*Ptr;};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK*);
struct Entry{char gap[0x40];int state;int tail;};
struct Rows_140183450{Entry*data;unsigned long long count;};
struct MessageVector_140183450
{
    void Resize(unsigned long long); // 0x0000000140183450
};
struct Owner{void*gap;Rows_140183450 rows;char reserved[0x268-0x18];unsigned long long current;RTL_SRWLOCK lock;bool active;};
// Non-original owner view, observed rows/index/lock and lazy active-slot semantics.
// 0x0000000140182FA0
Entry* sub_0000000140182FA0(Owner*self){AcquireSRWLockExclusive(&self->lock);if(!self->rows.count)((MessageVector_140183450*)(&self->rows))->Resize(8);Entry*entry;auto& tActive = self->active;
    if(tActive){entry=self->rows.data+self->current;}else{if(!self->rows.count)((MessageVector_140183450*)(&self->rows))->Resize(8);entry=self->rows.data+self->current;tActive=true;entry->state=1;}ReleaseSRWLockExclusive(&self->lock);return entry;}
