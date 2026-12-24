
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
struct Entry{char unknown[0x38];int state;char tail[4];};struct sub_0000000140C0B920_Array{Entry*data;unsigned long long count;};
void Resize(sub_0000000140C0B920_Array*,int); // 0x0000000140064FA0
struct Owner{void*unknown;sub_0000000140C0B920_Array rows;char gap[0x2a8-0x18];unsigned long long next;void*lock;bool active;Entry*Current(){if(!rows.count)Resize(&rows,10);return rows.data+next;}};
// Non-original lazy current-slot accessor over the observed64B record span; no compiler barrier retained.
// 0x0000000140064180
Entry* sub_0000000140064180(Owner*self){AcquireSRWLockExclusive(&self->lock);if(!self->rows.count)Resize(&self->rows,10);Entry*entry;if(self->active)entry=self->rows.data+self->next;else{entry=self->Current();self->active=true;entry->state=1;}ReleaseSRWLockExclusive(&self->lock);return entry;}



