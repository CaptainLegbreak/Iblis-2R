struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

struct Object_1411712F0
{
    const void* pVtbl;
    unsigned long long n08;
    unsigned char n10, n11, n12, n13;
    unsigned int n14, n18, n1C, n20;
    char pad24[0x4];

    Object_1411712F0()
    {
        pVtbl = g_00000001417CBF80;
        n08 = 0;
        n14 = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        n10 = 0;
        n11 = 0;
        n12 = 0;
        n13 = 0;
    }
};

struct Message_141189CB0
{
    char pad00[0x18];
    Object_1411712F0* pObj;
    int n20;
};

void sub_0000000141189DB0(Message_141189CB0* pThis);   // 0x0000000141189DB0

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// 0x00000001411712F0
Object_1411712F0* sub_00000001411712F0(Message_141189CB0* pThis)
{
    if (pThis->n20 != 1)
    {
        sub_0000000141189DB0(pThis);
        // non-original: LTCG knew g_0000000141F2E780 does not alias pThis and hoisted the load above n20 = 1.
        IAllocator* pAlloc = g_0000000141F2E780;
        pThis->n20 = 1;
        if (!pAlloc)
        {
            g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
            pAlloc = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
            g_0000000141F2E780 = pAlloc;
        }
        pThis->pObj = new (pAlloc->Allocate(0x28, 0x10)) Object_1411712F0;
    }
    return pThis->pObj;
}
