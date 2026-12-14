// 0x0000000140EDBC20: resets the state: clears the flags, counters and four list counts, and drops the held reference.

struct RefCounted_140EDBC20
{
    struct Vtbl
    {
        void (*Slot0)(RefCounted_140EDBC20* pThis);
        void (*Destroy)(RefCounted_140EDBC20* pThis);
    };
    Vtbl* pVtbl;                            // 0x00
    long nRefs;                             // 0x08
};

#pragma pack(push, 1)
struct State_140EDBC20
{
    char unk0x00[8];
    int nCount08;                           // 0x08
    char unk0x0C[0x14];
    int nCount20;                           // 0x20
    char unk0x24[0x14];
    int nCount38;                           // 0x38
    char unk0x3C[0x14];
    int nCount50;                           // 0x50
    char unk0x54[5];
    unsigned short nFlags59;                // 0x59
    unsigned char bDirty;                   // 0x5B
    unsigned long long nValue5C;            // 0x5C
    char unk0x64[0xC];
    unsigned long long nValue70;            // 0x70
    unsigned long long nValue78;            // 0x78
    char unk0x80[8];
    int nCount88;                           // 0x88
    char unk0x8C[0xC];
    int nCount98;                           // 0x98
    char unk0x9C[0xC];
    int nCountA8;                           // 0xA8
    char unk0xAC[0xC];
    int nCountB8;                           // 0xB8
    char unk0xBC[4];
    RefCounted_140EDBC20* pHeld;            // 0xC0
};
#pragma pack(pop)

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);

// 0x0000000140EDBC20
void sub_0000000140EDBC20(State_140EDBC20* pThis)
{
    pThis->bDirty = 1;
    pThis->nValue70 = 0;
    pThis->nValue78 = 0;
    pThis->nValue5C = 0;
    pThis->nFlags59 = 0;
    pThis->nCount88 = 0;
    pThis->nCount98 = 0;
    pThis->nCountA8 = 0;
    pThis->nCountB8 = 0;
    RefCounted_140EDBC20* pHeld = pThis->pHeld;
    if (pHeld)
    {
        pThis->pHeld = nullptr;
        if (_InterlockedExchangeAdd(&pHeld->nRefs, -1) == 1)
            pHeld->pVtbl->Destroy(pHeld);
    }
    pThis->nCount08 = 0;
    pThis->nCount20 = 0;
    pThis->nCount38 = 0;
    pThis->nCount50 = 0;
}
