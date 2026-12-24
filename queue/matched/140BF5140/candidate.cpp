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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
extern const char g_0000000141645A60[];   // 0x0000000141645A60
struct Buffer{void*data;unsigned long long size;long long capacity;char unknown18[64];~Buffer(){if(capacity>=0){auto memory=data;sub_0000000140B3AC60()->Free(memory);}}};
struct Owner{void**table;char base[0x28];Buffer a,b;};
// Non-original explicit deleting-destructor view, two88Bbuffer members andactualbasevptrpublication.
// 0x0000000140BF5140
Owner* sub_0000000140BF5140(Owner*self,unsigned flags){self->b.~Buffer();self->a.~Buffer();self->table=reinterpret_cast<void**>((char*)g_0000000141645A60);if(flags&1)GetAllocator()->Free(self);return self;}


