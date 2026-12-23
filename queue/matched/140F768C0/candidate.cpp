extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Counted_1407E6130;
void sub_00000001407E6130(Counted_1407E6130** ppItems, int nFirst, int nEnd);   // 0x00000001407E6130
struct RefArray_1407E9A20;
void sub_00000001407E9A20(RefArray_1407E9A20* pArray);   // 0x00000001407E9A20
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0
// iblis: differs declared as the base destructors call it, with the member only (as in matched 0x1407E8A00)
extern const char g_00000001417B1850[];   // 0x00000001417B1850
extern const char g_00000001417560E8[];   // 0x00000001417560E8

inline void Free_1407E8A00(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Buffer_1407E8A00
{
    void* p;
    ~Buffer_1407E8A00()
    {
        if (p)
        {
            Free_1407E8A00(p);
            p = 0;
        }
    }
};

struct Shared_1407E8A00
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_1407E8A00
{
    Shared_1407E8A00* p;
    ~Ref_1407E8A00()
    {
        Shared_1407E8A00* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_1407E8A00(pShared);
        }
    }
};

struct Array_1407E8A00
{
    void* p;
    int n;
    ~Array_1407E8A00()
    {
        if (p)
        {
            sub_00000001407E6130((Counted_1407E6130**)p, 0, n);
            if (p)
            {
                Free_1407E8A00(p);
                p = 0;
            }
        }
    }
};

struct Items_140F768C0
{
    void* p;
    int n;
    ~Items_140F768C0()
    {
        if (p)
            sub_00000001407E6130((Counted_1407E6130**)p, 0, n);
        if (p)
        {
            Free_1407E8A00(p);
            p = 0;
        }
    }
};

// A counted reference whose last release lets the object delete itself.
struct SelfShared_140F768C0
{
    virtual void Slot0();
    virtual void Release();                 // 0x08
    long volatile nRefs;                    // 0x08
};
struct SelfRef_140F768C0
{
    SelfShared_140F768C0* p;
    ~SelfRef_140F768C0()
    {
        SelfShared_140F768C0* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            pShared->Release();
    }
};

struct Object_140F768C0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10];
    char t18[8];                            // 0x18
    char unk0x20[0x30];
    Buffer_1407E8A00 t50;                   // 0x50
    char unk0x58[0x8];
    Buffer_1407E8A00 t60;                   // 0x60
    char unk0x68[0x8];
    char t70[0x10];                         // 0x70
    char t80[0x10];                         // 0x80
    char t90[0x10];                         // 0x90
    char tA0[0x10];                         // 0xA0
    char tB0[0x10];                         // 0xB0
    char tC0[0x10];                         // 0xC0
    char tD0[0x10];                         // 0xD0
    char tE0[0x10];                         // 0xE0
    Items_140F768C0 tF0;                    // 0xF0
    SelfRef_140F768C0 t100;                 // 0x100
    char unk0x108[0x28];
    Ref_1407E8A00 t130;                     // 0x130
};

// Destructor: drops the references, frees the item array, destroys the eight reference arrays and the two
// buffers, then runs the base's.
// 0x0000000140F768C0
void sub_0000000140F768C0(Object_140F768C0* pThis)
{
    pThis->pVtbl = g_00000001417B1850;
    pThis->t130.~Ref_1407E8A00();
    pThis->t100.~SelfRef_140F768C0();
    pThis->tF0.~Items_140F768C0();
    sub_00000001407E9A20((RefArray_1407E9A20*)pThis->tE0);
    sub_00000001407E9A20((RefArray_1407E9A20*)pThis->tD0);
    sub_00000001407E9A20((RefArray_1407E9A20*)pThis->tC0);
    sub_00000001407E9A20((RefArray_1407E9A20*)pThis->tB0);
    sub_00000001407E9A20((RefArray_1407E9A20*)pThis->tA0);
    sub_00000001407E9A20((RefArray_1407E9A20*)pThis->t90);
    sub_00000001407E9A20((RefArray_1407E9A20*)pThis->t80);
    sub_00000001407E9A20((RefArray_1407E9A20*)pThis->t70);
    pThis->t60.~Buffer_1407E8A00();
    pThis->t50.~Buffer_1407E8A00();
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pThis->t18);
}
