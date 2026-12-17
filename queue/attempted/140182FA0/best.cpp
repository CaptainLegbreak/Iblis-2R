struct RTL_SRWLOCK{void*Ptr;};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK*);
struct Entry{char gap[0x40];int state;int tail;};
struct Rows_140183450{Entry*data;unsigned long long count;};
void sub_0000000140183450(Rows_140183450*,unsigned long long); // 0x0000000140183450
struct Owner{void*gap;Rows_140183450 rows;char reserved[0x268-0x18];unsigned long long current;RTL_SRWLOCK lock;bool active;};
// Non-original owner view, observed rows/index/lock and lazy active-slot semantics.
// 0x0000000140182FA0
Entry* sub_0000000140182FA0(Owner*self){AcquireSRWLockExclusive(&self->lock);if(!self->rows.count)sub_0000000140183450(&self->rows,8);Entry*entry;if(self->active){entry=self->rows.data+self->current;}else{if(!self->rows.count)sub_0000000140183450(&self->rows,8);entry=self->rows.data+self->current;self->active=true;entry->state=1;}ReleaseSRWLockExclusive(&self->lock);return entry;}

