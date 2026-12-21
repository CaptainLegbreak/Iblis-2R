struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
extern char g_00000001418044C8[]; // 0x00000001418044C8
struct Service;
struct ServiceVtbl{void* slots[8];void(*Release)(Service*,unsigned);};struct Service{ServiceVtbl* vptr;};
struct Owner{void* vptr;unsigned id;unsigned pad;Service* service;};

// A buffer that is freed through the process allocator unless its capacity is negative (not owned).
static inline void FreeOwnedBuffer_140C066E0(char* pBytes, unsigned long long nDataOffset)
{
    if (*reinterpret_cast<long long*>(pBytes + nDataOffset + 0x10) >= 0)
    {
        void* pData = *reinterpret_cast<void**>(pBytes + nDataOffset);
        sub_0000000140BB4BD0()->Free(pData);
        *reinterpret_cast<void**>(pBytes + nDataOffset) = nullptr;
    }
}

// Service teardown: frees the four owned buffers (last member first), restores the base vtable and releases the
// service id.
// 0x0000000140C066E0
void sub_0000000140C066E0(Owner* self)
{
    char* pBytes = reinterpret_cast<char*>(self);
    FreeOwnedBuffer_140C066E0(pBytes, 0x338);
    FreeOwnedBuffer_140C066E0(pBytes, 0x238);
    FreeOwnedBuffer_140C066E0(pBytes, 0x128);
    FreeOwnedBuffer_140C066E0(pBytes, 0x30);
    self->vptr = &g_00000001418044C8;
    self->service->vptr->Release(self->service, self->id);
}
