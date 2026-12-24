extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Counted_140775010;
void sub_0000000140775010(Counted_140775010** ppItems, int nFirst, int nEnd);   // 0x0000000140775010
struct SmallArray_000000014077BB60;
void sub_000000014077BBD0(SmallArray_000000014077BB60* pMember);   // 0x000000014077BBD0
// iblis: differs its second argument is read by nothing and this call leaves the register alone
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0

inline void Free_140F127F0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Buffer_140F127F0
{
    void* p;
    ~Buffer_140F127F0()
    {
        if (p)
        {
            Free_140F127F0(p);
            p = 0;
        }
    }
};

struct Shared_140F127F0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_140F127F0
{
    Shared_140F127F0* p;
    ~Ref_140F127F0()
    {
        Shared_140F127F0* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_140F127F0(pShared);
        }
    }
};

struct Array_140F127F0
{
    void* p;
    int n;
    ~Array_140F127F0()
    {
        if (p)
        {
            sub_0000000140775010((Counted_140775010**)p, 0, n);
            if (p)
            {
                Free_140F127F0(p);
                p = 0;
            }
        }
    }
};

struct Object_140F127F0
{
    const void* pVtbl;                      // 0x00
    char pad08[0x10];
    char t18[0x40];                         // 0x18
    Ref_140F127F0 t58;                      // 0x58
    Array_140F127F0 t60;                    // 0x60
    Array_140F127F0 t70;                    // 0x70
    Array_140F127F0 t80;                    // 0x80
    Array_140F127F0 t90;                    // 0x90
    Array_140F127F0 tA0;                    // 0xA0
    Array_140F127F0 tB0;                    // 0xB0
    Array_140F127F0 tC0;                    // 0xC0
    Array_140F127F0 tD0;                    // 0xD0
    Array_140F127F0 tE0;                    // 0xE0
    Array_140F127F0 tF0;                    // 0xF0
    Array_140F127F0 t100;                   // 0x100
    Array_140F127F0 t110;                   // 0x110
    Array_140F127F0 t120;                   // 0x120
    Array_140F127F0 t130;                   // 0x130
    Buffer_140F127F0 t140;                  // 0x140
    char pad148[0x10];
    Buffer_140F127F0 t158;                  // 0x158
    char pad160[0x10];
    Array_140F127F0 t170;                   // 0x170
};

// Destructor: frees the buffers and drops the references from the last member to the first, then runs the base's.
// 0x0000000140F127F0
void sub_0000000140F127F0(Object_140F127F0* pThis, int nUnused)
{
    if (pThis->t170.p)
        sub_0000000140775010((Counted_140775010**)pThis->t170.p, 0, pThis->t170.n);
    if (pThis->t170.p)
    {
        Free_140F127F0(pThis->t170.p);
        pThis->t170.p = 0;
    }
    pThis->t158.~Buffer_140F127F0();
    pThis->t140.~Buffer_140F127F0();
    pThis->t130.~Array_140F127F0();
    pThis->t120.~Array_140F127F0();
    pThis->t110.~Array_140F127F0();
    pThis->t100.~Array_140F127F0();
    pThis->tF0.~Array_140F127F0();
    pThis->tE0.~Array_140F127F0();
    pThis->tD0.~Array_140F127F0();
    pThis->tC0.~Array_140F127F0();
    pThis->tB0.~Array_140F127F0();
    pThis->tA0.~Array_140F127F0();
    pThis->t90.~Array_140F127F0();
    pThis->t80.~Array_140F127F0();
    pThis->t70.~Array_140F127F0();
    pThis->t60.~Array_140F127F0();
    pThis->t58.~Ref_140F127F0();
    pThis->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(reinterpret_cast<SmallArray_000000014077BB60*>(pThis->t18));
}
