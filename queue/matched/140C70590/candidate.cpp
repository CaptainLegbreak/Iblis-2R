struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
extern char g_00000001417320E0[]; // 0x00000001417320E0
struct Buffer{void*data;unsigned long long size;long long capacity;char unknown18[64];~Buffer(){if(capacity>=0){auto memory=data;sub_0000000140BB4BD0()->Free(memory);}}};
struct Owner{void**table;char base[0x28];Buffer a,b;};
// Non-original explicit deleting-destructor view, two88Bbuffer members andactualbasevptrpublication.
// 0x0000000140C70590
Owner* sub_0000000140C70590(Owner*self,unsigned flags){self->b.~Buffer();self->a.~Buffer();self->table=reinterpret_cast<void**>(g_00000001417320E0);if(flags&1)GetAllocator()->Free(self);return self;}


