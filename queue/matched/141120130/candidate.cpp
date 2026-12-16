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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_00000001417E6F20[];   // 0x00000001417E6F20

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Repeated_141120130
{
    const void* pVtbl;
    void* p08;
    void* p10;
    void* p18;
    void* p20;
    void* p28;
};

inline Repeated_141120130* Construct_141120130(void* pMemory)
{
    Repeated_141120130* p = (Repeated_141120130*)pMemory;
    p->pVtbl = g_00000001417E6F20;
    p->p08 = nullptr;
    p->p10 = nullptr;
    p->p18 = nullptr;
    p->p20 = nullptr;
    p->p28 = nullptr;
    return p;
}

struct Owner_141120130
{
    char _unk0x00[0x10];
    unsigned int dwFlags;                   // 0x10
    char _unk0x14[0x14];
    Repeated_141120130* pObject;            // 0x28
};

// Sets flag 4, creates the 0x30-byte object at +0x28 when there is none yet, and returns it.
// 0x0000000141120130
Repeated_141120130* sub_0000000141120130(Owner_141120130* pOwner)
{
    pOwner->dwFlags |= 4;
    if (!pOwner->pObject)
    {
        void* pMemory = GetAllocator()->Alloc(0x30, 0x10);
        pOwner->pObject = pMemory ? Construct_141120130(pMemory) : nullptr;
    }
    return pOwner->pObject;
}
