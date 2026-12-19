
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
struct Entry{char unknown[0x38];int state;char tail[4];};struct sub_0000000140C8BBA0_Array{Entry*data;unsigned long long count;};
void sub_00000001404E9300(sub_0000000140C8BBA0_Array*,int); // 0x00000001404E9300
struct Owner{void*unknown;sub_0000000140C8BBA0_Array rows;char gap[0xa8-0x18];unsigned long long next;void*lock;bool active;Entry*Current(){if(!rows.count)sub_00000001404E9300(&rows,2);return rows.data+next;}};
// Non-original lazy current-slot accessor over the observed64B record span; no compiler barrier retained.
// 0x00000001404E91A0
Entry* sub_00000001404E91A0(Owner*self){AcquireSRWLockExclusive(&self->lock);if(!self->rows.count)sub_00000001404E9300(&self->rows,2);Entry*entry;if(self->active)entry=self->rows.data+self->next;else{entry=self->Current();self->active=true;entry->state=1;}ReleaseSRWLockExclusive(&self->lock);return entry;}



