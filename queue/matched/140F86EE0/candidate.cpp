extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Counted_1407E6130;
void sub_00000001407E6130(Counted_1407E6130** ppItems, int nFirst, int nEnd);   // 0x00000001407E6130
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0
extern const char g_00000001417560E8[];   // 0x00000001417560E8

inline void Free_140F86EE0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Shared_140F86EE0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_140F86EE0
{
    Shared_140F86EE0* p;
    ~Ref_140F86EE0()
    {
        Shared_140F86EE0* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_140F86EE0(pShared);
        }
    }
};

struct Array_140F86EE0
{
    void* p;
    int n;
    ~Array_140F86EE0()
    {
        if (p)
        {
            sub_00000001407E6130((Counted_1407E6130**)p, 0, n);
            if (p)
            {
                Free_140F86EE0(p);
                p = 0;
            }
        }
    }
};

struct Object_140F86EE0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10];
    char t18[8];                    // 0x18
    char unk0x20[0x38];
    Ref_140F86EE0 t58;                      // 0x58
    Ref_140F86EE0 t60;                      // 0x60
    Ref_140F86EE0 t68;                      // 0x68
    Ref_140F86EE0 t70;                      // 0x70
    Ref_140F86EE0 t78;                      // 0x78
    Ref_140F86EE0 t80;                      // 0x80
    Ref_140F86EE0 t88;                      // 0x88
    Ref_140F86EE0 t90;                      // 0x90
    Ref_140F86EE0 t98;                      // 0x98
    Ref_140F86EE0 tA0;                      // 0xA0
    Array_140F86EE0 tA8;                    // 0xA8
};

// Destructor: frees the buffers and drops the references from the last member to the first, then runs the base's.
// 0x0000000140F86EE0
void sub_0000000140F86EE0(Object_140F86EE0* pThis)
{
    pThis->tA8.~Array_140F86EE0();
    pThis->tA0.~Ref_140F86EE0();
    pThis->t98.~Ref_140F86EE0();
    pThis->t90.~Ref_140F86EE0();
    pThis->t88.~Ref_140F86EE0();
    pThis->t80.~Ref_140F86EE0();
    pThis->t78.~Ref_140F86EE0();
    pThis->t70.~Ref_140F86EE0();
    pThis->t68.~Ref_140F86EE0();
    pThis->t60.~Ref_140F86EE0();
    pThis->t58.~Ref_140F86EE0();
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pThis->t18);
}
