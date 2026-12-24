extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern void* g_00000001416C9730[];   // 0x00000001416C9730
extern void* g_00000001416C9770[];   // 0x00000001416C9770
extern void* g_00000001416C26B8[];   // 0x00000001416C26B8
extern void* vt_DerivedSecond_140F396C0[];   // 0x00000001416C0F58
extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern char g_000000014162FB10[];   // 0x000000014162FB10

struct Member30_140E5A4E0
{
    char aData[8];
    ~Member30_140E5A4E0();   // 0x0000000140E86320
};

struct RefCounted_140F1BCF0
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;                    // 0x08
};

struct Object_140F1BCF0
{
    void** volatile pVtbl;
    char pad0x08[0x10];
    void** volatile pSecondVtbl;            // 0x18
    char pad0x20[0x10];
    Member30_140E5A4E0 tMember;             // 0x30
    char pad0x38[0x78 - 0x38];
    RefCounted_140F1BCF0* pRef;                    // 0x78
};

// Destructor: drops the reference at 0x78, then runs the base destructor (member at 0x30, both vtables reset).
// 0x0000000140F1BCF0
void sub_0000000140F1BCF0(Object_140F1BCF0* pThis)
{
    pThis->pVtbl = g_00000001416C9730;
    pThis->pSecondVtbl = g_00000001416C9770;
    RefCounted_140F1BCF0* pRef = pThis->pRef;
    if (pRef && _InterlockedExchangeAdd(&pRef->nRefs, -1) == 1)
        pRef->Release();
    pThis->pVtbl = g_00000001416C26B8;
    pThis->pSecondVtbl = vt_DerivedSecond_140F396C0;
    pThis->tMember.~Member30_140E5A4E0();
    pThis->pSecondVtbl = reinterpret_cast<void**>((char*)g_0000000141645A60);
    pThis->pVtbl = reinterpret_cast<void**>(g_000000014162FB10);
}
