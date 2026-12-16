// Destructor: each level installs its vtables and releases what it owns, the fixed reference list first, then the
// held reference, then the base's small-buffer reference array.
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern const char g_00000001417B0090[];   // 0x00000001417B0090
extern const char g_00000001417B0060[];   // 0x00000001417B0060
extern void* g_00000001417AFCB8[];   // 0x00000001417AFCB8
extern void* vt_DerivedSecond_140FBD990[];   // 0x00000001417AE598
extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_000000014171B3F0[];   // 0x000000014171B3F0

struct Counted_1407E6130
{
    virtual ~Counted_1407E6130();
    long volatile nRefs;            // 0x08
};
void sub_00000001407E6130(Counted_1407E6130** ppItems, int nFirst, int nEnd);   // 0x00000001407E6130

struct Member30_140EDE7B0
{
    char aData[0x30];

    ~Member30_140EDE7B0();   // 0x0000000140F0A650
};

struct RefCounted_140F47EB0
{
    virtual void vfunc0();
    virtual void Destroy();            // +0x08
    long nRefs;                        // 0x08
};

struct FixedList_140F47EB0
{
    int nCount;                        // 0x00
    Counted_1407E6130* aItems[4];      // 0x08

    Counted_1407E6130** Data()
    {
        return reinterpret_cast<Counted_1407E6130**>((reinterpret_cast<unsigned long long>(this) + 0xB) & ~7ull);
    }
};

struct Object_140F47EB0
{
    const void* volatile pVtbl;        // 0x00
    char pad08[0x18 - 0x08];
    const void* volatile pVtbl18;      // 0x18
    char pad20[0x30 - 0x20];
    Member30_140EDE7B0 tMember;        // 0x30
    RefCounted_140F47EB0* pHeld;       // 0x60
    char pad68[0x88 - 0x68];
    FixedList_140F47EB0 tList;         // 0x88
};

// 0x0000000140F47EB0
void sub_0000000140F47EB0(Object_140F47EB0* pThis)
{
    pThis->pVtbl = g_00000001417B0090;
    pThis->pVtbl18 = g_00000001417B0060;
    sub_00000001407E6130(pThis->tList.Data(), 0, pThis->tList.nCount);
    RefCounted_140F47EB0* pHeld = pThis->pHeld;
    if (pHeld && _InterlockedExchangeAdd(&pHeld->nRefs, -1) == 1)
        pHeld->Destroy();
    pThis->pVtbl = g_00000001417AFCB8;
    pThis->pVtbl18 = vt_DerivedSecond_140FBD990;
    pThis->tMember.~Member30_140EDE7B0();
    pThis->pVtbl18 = g_00000001417320E0;
    pThis->pVtbl = g_000000014171B3F0;
}
