extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Counted_140775010;
void sub_0000000140775010(Counted_140775010** ppItems, int nFirst, int nEnd);   // 0x0000000140775010
struct RefArray_140778900;
void sub_0000000140778900(RefArray_140778900* pArray);   // 0x0000000140778900
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0
// iblis: differs declared as the base destructors call it, with the member only (as in matched 0x1407778E0)
extern const char g_00000001416C4280[];   // 0x00000001416C4280
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0

inline void Free_1407778E0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Buffer_1407778E0
{
    void* p;
    ~Buffer_1407778E0()
    {
        if (p)
        {
            Free_1407778E0(p);
            p = 0;
        }
    }
};

struct Shared_1407778E0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_1407778E0
{
    Shared_1407778E0* p;
    ~Ref_1407778E0()
    {
        Shared_1407778E0* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_1407778E0(pShared);
        }
    }
};

struct Array_1407778E0
{
    void* p;
    int n;
    ~Array_1407778E0()
    {
        if (p)
        {
            sub_0000000140775010((Counted_140775010**)p, 0, n);
            if (p)
            {
                Free_1407778E0(p);
                p = 0;
            }
        }
    }
};

struct Items_140EF2590
{
    void* p;
    int n;
    ~Items_140EF2590()
    {
        if (p)
            sub_0000000140775010((Counted_140775010**)p, 0, n);
        if (p)
        {
            Free_1407778E0(p);
            p = 0;
        }
    }
};

// A counted reference whose last release lets the object delete itself.
struct SelfShared_140EF2590
{
    virtual void Slot0();
    virtual void Release();                 // 0x08
    long volatile nRefs;                    // 0x08
};
struct SelfRef_140EF2590
{
    SelfShared_140EF2590* p;
    ~SelfRef_140EF2590()
    {
        SelfShared_140EF2590* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            pShared->Release();
    }
};

struct Object_140EF2590
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10];
    char t18[8];                            // 0x18
    char unk0x20[0x30];
    Buffer_1407778E0 t50;                   // 0x50
    char unk0x58[0x8];
    Buffer_1407778E0 t60;                   // 0x60
    char unk0x68[0x8];
    char t70[0x10];                         // 0x70
    char t80[0x10];                         // 0x80
    char t90[0x10];                         // 0x90
    char tA0[0x10];                         // 0xA0
    char tB0[0x10];                         // 0xB0
    char tC0[0x10];                         // 0xC0
    char tD0[0x10];                         // 0xD0
    char tE0[0x10];                         // 0xE0
    Items_140EF2590 tF0;                    // 0xF0
    SelfRef_140EF2590 t100;                 // 0x100
    char unk0x108[0x28];
    Ref_1407778E0 t130;                     // 0x130
};

// Destructor: drops the references, frees the item array, destroys the eight reference arrays and the two
// buffers, then runs the base's.
// 0x0000000140EF2590
void sub_0000000140EF2590(Object_140EF2590* pThis)
{
    pThis->pVtbl = g_00000001416C4280;
    pThis->t130.~Ref_1407778E0();
    pThis->t100.~SelfRef_140EF2590();
    pThis->tF0.~Items_140EF2590();
    sub_0000000140778900((RefArray_140778900*)pThis->tE0);
    sub_0000000140778900((RefArray_140778900*)pThis->tD0);
    sub_0000000140778900((RefArray_140778900*)pThis->tC0);
    sub_0000000140778900((RefArray_140778900*)pThis->tB0);
    sub_0000000140778900((RefArray_140778900*)pThis->tA0);
    sub_0000000140778900((RefArray_140778900*)pThis->t90);
    sub_0000000140778900((RefArray_140778900*)pThis->t80);
    sub_0000000140778900((RefArray_140778900*)pThis->t70);
    pThis->t60.~Buffer_1407778E0();
    pThis->t50.~Buffer_1407778E0();
    pThis->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(pThis->t18);
}
