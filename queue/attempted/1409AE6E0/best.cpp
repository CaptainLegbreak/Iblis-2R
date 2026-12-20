extern "C" long _InterlockedIncrement(long volatile*);
#pragma intrinsic(_InterlockedIncrement)
void* sub_00000001403264A0(void* pObject);   // 0x00000001403264A0

extern const char g_00000001417610B8[];   // 0x00000001417610B8
extern const char g_00000001417610D8[];   // 0x00000001417610D8
extern const char g_0000000141761048[];   // 0x0000000141761048

struct Shared_1409AE6E0
{
    const void* pVtbl;
    long volatile nRefs;            // 0x08
};
extern Shared_1409AE6E0* g_0000000141E2A1F8;   // 0x0000000141E2A1F8

struct Slot_1409AE6E0
{
    unsigned char data[0xC];
};

struct Object_1409AE6E0
{
    const void* pVtbl;              // 0x00
    long volatile nRefs;                     // 0x08
    long volatile nWeak;                   // 0x0C
    unsigned char b10;              // 0x10
    unsigned char nFlags11;         // 0x11
    unsigned long long q18;         // 0x18
    unsigned long long q20;         // 0x20
    int n28;                        // 0x28
    unsigned long long q30;         // 0x30
    unsigned long long q38;         // 0x38
    Slot_1409AE6E0 aSlots[2];       // 0x40
    int nIndex;                     // 0x58
    int nKind;                      // 0x5C
    unsigned char b60;              // 0x60
    int n64;                        // 0x64
    unsigned char b68;              // 0x68
    unsigned long long q70;         // 0x70
    unsigned long long q78;         // 0x78
    long volatile n80;                     // 0x80
    float f84;                      // 0x84
    short w88;                      // 0x88
    int n8C;                        // 0x8C
    float f90;                      // 0x90
    short w94;                      // 0x94
    unsigned char b96;              // 0x96
    unsigned long long q98;         // 0x98
    Shared_1409AE6E0* pShared;      // 0xA0
    void* pData;                    // 0xA8
    unsigned long long nSize;       // 0xB0
    unsigned long long nCapacity;   // 0xB8
    unsigned char aInline[0x18];    // 0xC0
    unsigned long long qD8;         // 0xD8
    unsigned long long qE0;         // 0xE0
    unsigned int nHash;             // 0xE8
    Shared_1409AE6E0* pSharedF0;    // 0xF0
    Shared_1409AE6E0* pSharedF8;    // 0xF8
    float f100;                     // 0x100
    int n104;                       // 0x104
    short w108;                     // 0x108
    int n10C;                       // 0x10C
    int n110;                       // 0x110
};

static __forceinline void Assign(Shared_1409AE6E0** ppSlot)
{
    Shared_1409AE6E0* pShared = g_0000000141E2A1F8;
    *ppSlot = pShared;
    if (pShared)
        _InterlockedIncrement(&pShared->nRefs);
}

// 0x00000001409AE6E0
Object_1409AE6E0* sub_00000001409AE6E0(Object_1409AE6E0* pThis, int nKind)
{
    pThis->nRefs = 0;
    pThis->nWeak = 0;
    *(const void* volatile*)&pThis->pVtbl = g_00000001417610B8;
    *(volatile unsigned char*)&pThis->nFlags11 &= 0xFC;
    pThis->b10 = 0;
    pThis->q18 = 0;
    pThis->q20 = 0;
    *(const void* volatile*)&pThis->pVtbl = g_00000001417610D8;
    pThis->q30 = 0;
    pThis->q38 = 0;
    pThis->n28 = 0;
    Slot_1409AE6E0* pSlot = pThis->aSlots;
    for (unsigned long long nCount = 2; nCount != 0; --nCount)
    {
        sub_00000001403264A0(pSlot);
        ++pSlot;
    }
    pThis->nIndex = -1;
    pThis->pVtbl = g_0000000141761048;
    pThis->nKind = nKind;
    pThis->b60 = 0;
    pThis->n64 = 0;
    pThis->b68 = 0;
    pThis->q70 = 0;
    pThis->q78 = 0;
    pThis->n80 = 0;
    pThis->f84 = 0.0f;
    pThis->w88 = 0;
    pThis->n8C = 0;
    pThis->f90 = 0.5f;
    pThis->w94 = 0;
    pThis->b96 = 0;
    pThis->q98 = 0;
    Assign(&pThis->pShared);
    pThis->nSize = 0;
    pThis->pData = pThis->aInline;
    pThis->nCapacity = 0x8000000000000001ull;
    pThis->qD8 = 0;
    pThis->qE0 = 0;
    pThis->nHash = 0x811C9DC5;
    Assign(&pThis->pSharedF0);
    Assign(&pThis->pSharedF8);
    pThis->f100 = 1.0f;
    pThis->n104 = 0;
    pThis->w108 = 0;
    pThis->n10C = 0;
    pThis->n110 = 0;
    return pThis;
}
