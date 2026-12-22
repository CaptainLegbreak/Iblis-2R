#include <intrin.h>
// non-original: memory-read phase completes the selected slot address before publishing active state.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
struct Element140C89D70{char unknown[0x60];int state;char tail[4];};
struct Pool140C89D70{Element140C89D70* data;long long count;};
struct MessageVector_140086800
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140086800
};
struct Owner_140085A90{void* unknown;Pool140C89D70 slots;char gap[0x78];unsigned long long next;void* lock;bool active;Element140C89D70* Current(){if(!slots.count)((MessageVector_140086800*)(&slots))->Resize(1);return slots.data+next;}};
// Inferred locked lazy slot activation; actual canonical array/record layouts reused, next-slot index follows the checked current-slot field.
// 0x0000000140085A90
Element140C89D70* sub_0000000140085A90(Owner_140085A90* self){AcquireSRWLockExclusive(&self->lock);if(!self->slots.count)((MessageVector_140086800*)(&self->slots))->Resize(1);decltype(self->Current()) slot;if(self->active)slot=self->slots.data+self->next;else{slot=self->Current();_ReadWriteBarrier();self->active=true;slot->state=1;}ReleaseSRWLockExclusive(&self->lock);return slot;}
