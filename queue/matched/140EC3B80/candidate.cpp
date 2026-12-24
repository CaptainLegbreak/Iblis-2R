// Destructor: each level installs its vtables and releases what it owns, the fixed reference list first, then the
// held reference, then the base's small-buffer reference array.
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern char g_00000001416C2A70[];   // 0x00000001416C2A70
extern char g_00000001416C2A40[];   // 0x00000001416C2A40
extern void* g_00000001416C26B8[];   // 0x00000001416C26B8
extern void* vt_DerivedSecond_140F396C0[];   // 0x00000001416C0F58
extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern char g_000000014162FB10[];   // 0x000000014162FB10

struct Counted_140775010
{
    virtual ~Counted_140775010();
    long volatile nRefs;            // 0x08
};
void sub_0000000140775010(Counted_140775010** ppItems, int nFirst, int nEnd);   // 0x0000000140775010

struct Member30_140E5A4E0
{
    char aData[0x30];

    ~Member30_140E5A4E0();   // 0x0000000140E86320
};

struct RefCounted_140EC3B80
{
    virtual void vfunc0();
    virtual void Destroy();            // +0x08
    long nRefs;                        // 0x08
};

struct FixedList_140EC3B80
{
    int nCount;                        // 0x00
    Counted_140775010* aItems[4];      // 0x08

    Counted_140775010** Data()
    {
        return reinterpret_cast<Counted_140775010**>((reinterpret_cast<unsigned long long>(this) + 0xB) & ~7ull);
    }
};

struct Object_140EC3B80
{
    const void* volatile pVtbl;        // 0x00
    char pad08[0x18 - 0x08];
    const void* volatile pVtbl18;      // 0x18
    char pad20[0x30 - 0x20];
    Member30_140E5A4E0 tMember;        // 0x30
    RefCounted_140EC3B80* pHeld;       // 0x60
    char pad68[0x88 - 0x68];
    FixedList_140EC3B80 tList;         // 0x88
};

// 0x0000000140EC3B80
void sub_0000000140EC3B80(Object_140EC3B80* pThis)
{
    pThis->pVtbl = g_00000001416C2A70;
    pThis->pVtbl18 = g_00000001416C2A40;
    sub_0000000140775010(pThis->tList.Data(), 0, pThis->tList.nCount);
    RefCounted_140EC3B80* pHeld = pThis->pHeld;
    if (pHeld && _InterlockedExchangeAdd(&pHeld->nRefs, -1) == 1)
        pHeld->Destroy();
    pThis->pVtbl = g_00000001416C26B8;
    pThis->pVtbl18 = vt_DerivedSecond_140F396C0;
    pThis->tMember.~Member30_140E5A4E0();
    pThis->pVtbl18 = g_0000000141645A60;
    pThis->pVtbl = g_000000014162FB10;
}
