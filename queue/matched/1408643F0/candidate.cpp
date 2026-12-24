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
extern const char g_000000014169B820[];     // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
extern IAllocator* g_pAllocator;      // 0x0000000141E3F510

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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*);
};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Object_1407E4890;
void sub_00000001407E4890(Object_1407E4890*); // 0x00000001407E4890
extern void** g_0000000141C1DCD0;             // 0x0000000141C1DCD0
struct Buffer
{
    void* pData;
    unsigned long long size;
    long long nCapacity;
};
struct Owner
{
    unsigned long long a, b;
    Buffer first, second;
};
template <class T>
inline void DeleteOwner(T* const& memory)
{
    auto allocator = GetAllocator();
    if (memory > 0)
        allocator->Free(memory);
}
// Non-original physical owner/member cleanup view, actual default/static allocators and return-this deletion convention.
// 0x00000001408643F0
Owner* sub_00000001408643F0(Owner* self)
{
    sub_00000001407E4890(reinterpret_cast<Object_1407E4890*>(reinterpret_cast<char*>(self) + 0x48));
    if (self->second.nCapacity >= 0)
    {
        auto pData = self->second.pData;
        sub_0000000140B3AC60()->Free(pData);
        self->second.pData = nullptr;
    }
    if (self->first.nCapacity >= 0)
    {
        auto pData = self->first.pData;
        if (pData)
        {
            using Free = void (*)(void*, void*);
            reinterpret_cast<Free>(g_0000000141C1DCD0[4])(&g_0000000141C1DCD0, pData);
        }
        self->first.pData = nullptr;
    }
    DeleteOwner(self);
    return self;
}
