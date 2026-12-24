extern "C" long _InterlockedDecrement(long volatile*);
#pragma intrinsic(_InterlockedDecrement)
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_14016E960
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct SharedPtr_1407E4930
{
    void* pObject;                          // 0x00
    RefCount_14016E960* pRef;               // 0x08
};

struct sub_00000001409198E0Strc;
struct Object_0000000140930360;
void sub_00000001409198E0(sub_00000001409198E0Strc* p);   // 0x00000001409198E0
void sub_00000001407DBB70(void* pData);   // 0x00000001407DBB70
void sub_00000001407E4890(Object_0000000140930360* pThis);   // 0x00000001407E4890

extern const void* const g_000000014166CBD8[];   // 0x000000014166CBD8

static inline void Release(RefCount_14016E960* pRef)
{
    if (pRef && _InterlockedDecrement(&pRef->nUses) == 0)
    {
        pRef->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRef->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRef->DeleteThis();
    }
}

struct Settings_1407E4930
{
    char aData[0xB0];

    __forceinline ~Settings_1407E4930() { sub_00000001407E4890(reinterpret_cast<Object_0000000140930360*>(this)); }
};

struct SharedHolder_1407E4930
{
    void* pValue;
    RefCount_14016E960* pRef;

    __forceinline ~SharedHolder_1407E4930() { Release(pRef); }
};

struct BlockHolder_1407E4930
{
    sub_00000001409198E0Strc* pBlock;

    __forceinline ~BlockHolder_1407E4930()
    {
        if (pBlock)
            sub_00000001409198E0(pBlock);
    }
};

struct Object_1407E4930
{
    const void* pVtbl;                      // 0x000
    char unk0x08[0x10];
    Settings_1407E4930 aSettings[6];        // 0x018
    SharedHolder_1407E4930 t438;            // 0x438
    SharedHolder_1407E4930 t448;            // 0x448
    SharedHolder_1407E4930 t458;            // 0x458
    SharedHolder_1407E4930 t468;            // 0x468
    BlockHolder_1407E4930 blocks0;          // 0x478
    BlockHolder_1407E4930 blocks1;          // 0x480
    BlockHolder_1407E4930 blocks2;          // 0x488
    BlockHolder_1407E4930 blocks3;          // 0x490
    char unk0x498[0x528 - 0x498];
    void* pOwned;                           // 0x528

    ~Object_1407E4930();
};

// Drops the owned object; the members then drop the four blocks, the four shared pointers and the six settings blocks.
// 0x00000001407E4930
Object_1407E4930::~Object_1407E4930()
{
    pVtbl = g_000000014166CBD8;
    if (pOwned)
        sub_00000001407DBB70(pOwned);
}
