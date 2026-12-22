extern "C" long _InterlockedDecrement(long volatile*);
#pragma intrinsic(_InterlockedDecrement)
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1401AC2B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct SharedPtr_140855AE0
{
    void* pObject;                          // 0x00
    RefCount_1401AC2B0* pRef;               // 0x08
};

struct sub_000000014098C480Strc;
struct Object_00000001409A2FA0;
void sub_000000014098C480(sub_000000014098C480Strc* p);   // 0x000000014098C480
void sub_000000014084CCB0(void* pData);   // 0x000000014084CCB0
void sub_0000000140855A40(Object_00000001409A2FA0* pThis);   // 0x0000000140855A40

extern const void* const g_0000000141759D60[];   // 0x0000000141759D60

static inline void Release(RefCount_1401AC2B0* pRef)
{
    if (pRef && _InterlockedDecrement(&pRef->nUses) == 0)
    {
        pRef->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRef->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRef->DeleteThis();
    }
}

struct Settings_140855AE0
{
    char aData[0xB0];

    __forceinline ~Settings_140855AE0() { sub_0000000140855A40(reinterpret_cast<Object_00000001409A2FA0*>(this)); }
};

struct SharedHolder_140855AE0
{
    void* pValue;
    RefCount_1401AC2B0* pRef;

    __forceinline ~SharedHolder_140855AE0() { Release(pRef); }
};

struct BlockHolder_140855AE0
{
    sub_000000014098C480Strc* pBlock;

    __forceinline ~BlockHolder_140855AE0()
    {
        if (pBlock)
            sub_000000014098C480(pBlock);
    }
};

struct Object_140855AE0
{
    const void* pVtbl;                      // 0x000
    char unk0x08[0x10];
    Settings_140855AE0 aSettings[6];        // 0x018
    SharedHolder_140855AE0 t438;            // 0x438
    SharedHolder_140855AE0 t448;            // 0x448
    SharedHolder_140855AE0 t458;            // 0x458
    SharedHolder_140855AE0 t468;            // 0x468
    BlockHolder_140855AE0 blocks0;          // 0x478
    BlockHolder_140855AE0 blocks1;          // 0x480
    BlockHolder_140855AE0 blocks2;          // 0x488
    BlockHolder_140855AE0 blocks3;          // 0x490
    char unk0x498[0x528 - 0x498];
    void* pOwned;                           // 0x528

    ~Object_140855AE0();
};

// Drops the owned object; the members then drop the four blocks, the four shared pointers and the six settings blocks.
// 0x0000000140855AE0
Object_140855AE0::~Object_140855AE0()
{
    pVtbl = g_0000000141759D60;
    if (pOwned)
        sub_000000014084CCB0(pOwned);
}
