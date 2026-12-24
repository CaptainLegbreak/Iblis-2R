extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Counted_1407E6130;
void sub_00000001407E6130(Counted_1407E6130** ppItems, int nFirst, int nEnd);   // 0x00000001407E6130
struct SmallArray_00000001407ECC80;
void sub_00000001407ECCF0(SmallArray_00000001407ECC80* pMember);   // 0x00000001407ECCF0
// iblis: differs its second argument is read by nothing and this call leaves the register alone
extern const char g_00000001417560E8[];   // 0x00000001417560E8

inline void Free_140F96B20(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Buffer_140F96B20
{
    void* p;
    ~Buffer_140F96B20()
    {
        if (p)
        {
            Free_140F96B20(p);
            p = 0;
        }
    }
};

struct Shared_140F96B20
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_140F96B20
{
    Shared_140F96B20* p;
    ~Ref_140F96B20()
    {
        Shared_140F96B20* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_140F96B20(pShared);
        }
    }
};

struct Array_140F96B20
{
    void* p;
    int n;
    ~Array_140F96B20()
    {
        if (p)
        {
            sub_00000001407E6130((Counted_1407E6130**)p, 0, n);
            if (p)
            {
                Free_140F96B20(p);
                p = 0;
            }
        }
    }
};

struct Object_140F96B20
{
    const void* pVtbl;                      // 0x00
    char pad08[0x10];
    char t18[0x40];                         // 0x18
    Ref_140F96B20 t58;                      // 0x58
    Array_140F96B20 t60;                    // 0x60
    Array_140F96B20 t70;                    // 0x70
    Array_140F96B20 t80;                    // 0x80
    Array_140F96B20 t90;                    // 0x90
    Array_140F96B20 tA0;                    // 0xA0
    Array_140F96B20 tB0;                    // 0xB0
    Array_140F96B20 tC0;                    // 0xC0
    Array_140F96B20 tD0;                    // 0xD0
    Array_140F96B20 tE0;                    // 0xE0
    Array_140F96B20 tF0;                    // 0xF0
    Array_140F96B20 t100;                   // 0x100
    Array_140F96B20 t110;                   // 0x110
    Array_140F96B20 t120;                   // 0x120
    Array_140F96B20 t130;                   // 0x130
    Buffer_140F96B20 t140;                  // 0x140
    char pad148[0x10];
    Buffer_140F96B20 t158;                  // 0x158
    char pad160[0x10];
    Array_140F96B20 t170;                   // 0x170
};

// Destructor: frees the buffers and drops the references from the last member to the first, then runs the base's.
// 0x0000000140F96B20
void sub_0000000140F96B20(Object_140F96B20* pThis, int nUnused)
{
    if (pThis->t170.p)
        sub_00000001407E6130((Counted_1407E6130**)pThis->t170.p, 0, pThis->t170.n);
    if (pThis->t170.p)
    {
        Free_140F96B20(pThis->t170.p);
        pThis->t170.p = 0;
    }
    pThis->t158.~Buffer_140F96B20();
    pThis->t140.~Buffer_140F96B20();
    pThis->t130.~Array_140F96B20();
    pThis->t120.~Array_140F96B20();
    pThis->t110.~Array_140F96B20();
    pThis->t100.~Array_140F96B20();
    pThis->tF0.~Array_140F96B20();
    pThis->tE0.~Array_140F96B20();
    pThis->tD0.~Array_140F96B20();
    pThis->tC0.~Array_140F96B20();
    pThis->tB0.~Array_140F96B20();
    pThis->tA0.~Array_140F96B20();
    pThis->t90.~Array_140F96B20();
    pThis->t80.~Array_140F96B20();
    pThis->t70.~Array_140F96B20();
    pThis->t60.~Array_140F96B20();
    pThis->t58.~Ref_140F96B20();
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(reinterpret_cast<SmallArray_00000001407ECC80*>(pThis->t18));
}
