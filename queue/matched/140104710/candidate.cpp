
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
struct Entry{char unknown[0x38];int state;char tail[4];};struct sub_0000000140C87C50_Array{Entry*data;unsigned long long count;};
void sub_0000000140104940(sub_0000000140C87C50_Array*,int); // 0x0000000140104940
struct Owner{void*unknown;sub_0000000140C87C50_Array rows;char gap[0x228-0x18];unsigned long long next;void*lock;bool active;Entry*Current(){if(!rows.count)sub_0000000140104940(&rows,8);return rows.data+next;}};
// Non-original lazy current-slot accessor over the observed64B record span; no compiler barrier retained.
// 0x0000000140104710
Entry* sub_0000000140104710(Owner*self){AcquireSRWLockExclusive(&self->lock);if(!self->rows.count)sub_0000000140104940(&self->rows,8);Entry*entry;if(self->active)entry=self->rows.data+self->next;else{entry=self->Current();self->active=true;entry->state=1;}ReleaseSRWLockExclusive(&self->lock);return entry;}



