
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
struct Entry{char unknown[0x38];int state;char tail[4];};struct sub_0000000140C10270_Array{Entry*data;unsigned long long count;};
void sub_000000014049CA20(sub_0000000140C10270_Array*,int); // 0x000000014049CA20
struct Owner{void*unknown;sub_0000000140C10270_Array rows;char gap[0xa8-0x18];unsigned long long next;void*lock;bool active;Entry*Current(){if(!rows.count)sub_000000014049CA20(&rows,2);return rows.data+next;}};
// Non-original lazy current-slot accessor over the observed64B record span; no compiler barrier retained.
// 0x000000014049C8C0
Entry* sub_000000014049C8C0(Owner*self){AcquireSRWLockExclusive(&self->lock);if(!self->rows.count)sub_000000014049CA20(&self->rows,2);Entry*entry;if(self->active)entry=self->rows.data+self->next;else{entry=self->Current();self->active=true;entry->state=1;}ReleaseSRWLockExclusive(&self->lock);return entry;}



