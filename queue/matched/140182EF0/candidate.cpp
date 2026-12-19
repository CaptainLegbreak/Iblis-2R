
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
struct Entry{char unknown[0x38];int state;char tail[4];};struct Table_140C894D0{Entry*data;unsigned long long count;};
void sub_0000000140183250(Table_140C894D0*,int); // 0x0000000140183250
struct Owner{void*unknown;Table_140C894D0 rows;char gap[0x128-0x18];unsigned long long next;void*lock;bool active;Entry*Current(){if(!rows.count)sub_0000000140183250(&rows,4);return rows.data+next;}};
// Non-original lazy current-slot accessor over the observed64B record span; no compiler barrier retained.
// 0x0000000140182EF0
Entry* sub_0000000140182EF0(Owner*self){AcquireSRWLockExclusive(&self->lock);if(!self->rows.count)sub_0000000140183250(&self->rows,4);Entry*entry;if(self->active)entry=self->rows.data+self->next;else{entry=self->Current();self->active=true;entry->state=1;}ReleaseSRWLockExclusive(&self->lock);return entry;}



