struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
        g_0000000141F2E780 = pAllocator;
    }
    return pAllocator;
}

extern const char g_0000000141717530[];   // 0x0000000141717530
extern const char g_0000000141717578[];   // 0x0000000141717578

struct Value_1400647C0;

// The caller's owning pointer, returned by value through the hidden return slot.
struct Owner_1400647C0
{
    Value_1400647C0* pValue;
    Owner_1400647C0(Value_1400647C0* p) : pValue(p) {}
    ~Owner_1400647C0();
};

// A small polymorphic value: an int and a flag after the vtable.
struct Value_1400647C0
{
    const void* pVtbl;   // 0x00
    int n8;              // 0x08
    bool bC;             // 0x0C

    Owner_1400647C0 sub_00000001400647C0() const;
};

// Clones the value into a new 16-byte block from the default allocator (base vtable, the int and the flag, then
// its own vtable) and returns it as an owner (null when the allocation fails).
// 0x00000001400647C0
Owner_1400647C0 Value_1400647C0::sub_00000001400647C0() const
{
    Value_1400647C0* pCopy = (Value_1400647C0*)GetAllocator()->Alloc(0x10, 0x10);
    if (pCopy)
    {
        pCopy->pVtbl = g_0000000141717530;
        pCopy->n8 = n8;
        pCopy->bC = bC;
        pCopy->pVtbl = g_0000000141717578;
        return Owner_1400647C0(pCopy);
    }
    return Owner_1400647C0(0);
}
