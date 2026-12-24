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
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    return pAllocator;
}

extern const char g_000000014162B7E0[];   // 0x000000014162B7E0
extern const char g_000000014162B828[];   // 0x000000014162B828

struct Value_14005F8C0;

// The caller's owning pointer, returned by value through the hidden return slot.
struct Owner_14005F8C0
{
    Value_14005F8C0* pValue;
    Owner_14005F8C0(Value_14005F8C0* p) : pValue(p) {}
    ~Owner_14005F8C0();
};

// A small polymorphic value: an int and a flag after the vtable.
struct Value_14005F8C0
{
    const void* pVtbl;   // 0x00
    int n8;              // 0x08
    bool bC;             // 0x0C

    Owner_14005F8C0 sub_000000014005F8C0() const;
};

// Clones the value into a new 16-byte block from the default allocator (base vtable, the int and the flag, then
// its own vtable) and returns it as an owner (null when the allocation fails).
// 0x000000014005F8C0
Owner_14005F8C0 Value_14005F8C0::sub_000000014005F8C0() const
{
    Value_14005F8C0* pCopy = (Value_14005F8C0*)GetAllocator()->Alloc(0x10, 0x10);
    if (pCopy)
    {
        pCopy->pVtbl = g_000000014162B7E0;
        pCopy->n8 = n8;
        pCopy->bC = bC;
        pCopy->pVtbl = g_000000014162B828;
        return Owner_14005F8C0(pCopy);
    }
    return Owner_14005F8C0(0);
}
