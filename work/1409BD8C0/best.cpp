// 0x00000001409BD8C0  Settings_1409BD8C0::Load
#include <intrin.h>
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030

struct SharedBody_1409BD8C0
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nFlags;                             // 0x10
    char pad14[0xC];                        // 0x14
    union
    {
        char aText[16];                     // 0x20
        const char* pExternal;
    };
    const char* GetData() const
    {
        const char* pText = aText;
        if (nFlags < 0)
            pText = pExternal;
        return pText;
    }
};
struct SharedRef_1409BD8C0
{
    SharedBody_1409BD8C0* pShared;         // 0x00
};
void sub_000000014061D0E0(SharedRef_1409BD8C0* pRef, SharedBody_1409BD8C0* pShared);   // 0x000000014061D0E0
extern SharedBody_1409BD8C0* g_0000000141E2A1F8;   // 0x0000000141E2A1F8

struct Self_14090CAC0;
struct Mapping_14090CAC0
{
    unsigned int n00;                       // 0x00
    unsigned int nCount;                    // 0x04
    int nOffset;                            // 0x08
};
Mapping_14090CAC0* sub_000000014090CAC0(Self_14090CAC0* self);   // 0x000000014090CAC0

struct TableEntry_1409BD8C0
{
    unsigned int nKey;                      // 0x00
    unsigned char bValue;                   // 0x04
    char pad05[0x13];                       // 0x05
    SharedBody_1409BD8C0* pText;            // 0x18
    char pad20[0x08];                       // 0x20
};
struct ConfigTable_1409BD8C0
{
    char unk00[0x30];                       // 0x00
    TableEntry_1409BD8C0* pEntries;         // 0x30
    unsigned int nCount;                    // 0x38
};
int sub_00000001409AE5C0(const ConfigTable_1409BD8C0* pTable, unsigned int nKey);   // 0x00000001409AE5C0

struct Settings_1409BD8C0
{
    char unk000[0x98];                      // 0x00
    Self_14090CAC0* p98;                    // 0x98
    char unk0A0[0x78];                      // 0xA0
    unsigned short mw118;                   // 0x118
    char unk11A[0x76];                      // 0x11A
    SharedRef_1409BD8C0 mt190;              // 0x190
    SharedRef_1409BD8C0 mt198;              // 0x198
    unsigned char mb1A0;                    // 0x1A0
    unsigned char mb1A1;                    // 0x1A1
    char unk1A2[0xE];                       // 0x1A2
    unsigned char mb1B0;                    // 0x1B0
    unsigned char mb1B1;                    // 0x1B1
};
struct ConfigOwner_1409BD8C0
{
    char unk00[0x20];                       // 0x00
    ConfigTable_1409BD8C0* pTable;          // 0x20
};

void sub_00000001409B41F0(Settings_1409BD8C0* pThis);   // 0x00000001409B41F0

extern unsigned int g_0000000141E533AC;   // 0x0000000141E533AC
extern unsigned int g_0000000141E533B0;   // 0x0000000141E533B0
extern unsigned int g_0000000141E533C4;   // 0x0000000141E533C4
extern unsigned int g_0000000141E53400;   // 0x0000000141E53400
extern unsigned int g_0000000141E53464;   // 0x0000000141E53464
extern unsigned int g_0000000141E53514;   // 0x0000000141E53514
extern unsigned int g_0000000141E53544;   // 0x0000000141E53544
extern unsigned int g_0000000141E535A8;   // 0x0000000141E535A8

static __forceinline TableEntry_1409BD8C0* FindEntry_1409BD8C0(ConfigTable_1409BD8C0* pTable, unsigned int nKey)
{
    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        if (nKey == pTable->pEntries[i].nKey)
            return &pTable->pEntries[i];
    }
    return nullptr;
}

static __forceinline bool GetBool_1409BD8C0(ConfigTable_1409BD8C0* pTable, unsigned int nKey)
{
    TableEntry_1409BD8C0* pEntry = FindEntry_1409BD8C0(pTable, nKey);
    return pEntry && pEntry->bValue != 0;
}

static __forceinline SharedBody_1409BD8C0* LookupText_1409BD8C0(ConfigTable_1409BD8C0* pTable, unsigned int nKey)
{
    TableEntry_1409BD8C0* pEntry = FindEntry_1409BD8C0(pTable, nKey);
    if (pEntry && pEntry->pText)
    {
        const char* pText = pEntry->pText->GetData();
        if (pText && *pText)
            return pEntry->pText;
    }
    return g_0000000141E2A1F8;
}

static __forceinline void Release_1409BD8C0(SharedBody_1409BD8C0* pBody)
{
    if (pBody && _InterlockedExchangeAdd(&pBody->nRefs, -1) == 1)
    {
        pBody->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pBody, 0);
        else
            sub_00000001407E3030(pBody, 0);
    }
}

static __forceinline void AssignText_1409BD8C0(SharedRef_1409BD8C0* pDst, SharedBody_1409BD8C0* pNew)
{
    SharedRef_1409BD8C0 tTemp;
    tTemp.pShared = pNew;
    if (tTemp.pShared)
        _InterlockedIncrement(&tTemp.pShared->nRefs);
    SharedBody_1409BD8C0* pOld = pDst->pShared;
    pDst->pShared = tTemp.pShared;
    tTemp.pShared = pOld;
    sub_000000014061D0E0(&tTemp, nullptr);
    Release_1409BD8C0(tTemp.pShared);
}

// 0x00000001409BD8C0
void sub_00000001409BD8C0(Settings_1409BD8C0* pThis, ConfigOwner_1409BD8C0* pOwner)
{
    sub_00000001409B41F0(pThis);
    Mapping_14090CAC0* pMapping = sub_000000014090CAC0(pThis->p98);
    if (pMapping)
    {
        unsigned char* pBase = reinterpret_cast<unsigned char*>(pMapping) + 8;
        unsigned char* pEnd = pBase + pMapping->nCount * 0x20 + pMapping->nOffset;
        unsigned char* pCur = pBase + *reinterpret_cast<int*>(pBase);
        if (pCur != pEnd)
        {
            for (; pCur != pEnd; pCur += 0x20)
            {
                if (pCur[0x1E] & 0x10)
                {
                    pThis->mw118 |= 0x4000;
                    break;
                }
            }
        }
    }
    AssignText_1409BD8C0(&pThis->mt190, LookupText_1409BD8C0(pOwner->pTable, g_0000000141E535A8));
    if (GetBool_1409BD8C0(pOwner->pTable, g_0000000141E533B0))
        pThis->mw118 |= 0x200;
    AssignText_1409BD8C0(&pThis->mt198, LookupText_1409BD8C0(pOwner->pTable, g_0000000141E53400));
    TableEntry_1409BD8C0* pEntry = FindEntry_1409BD8C0(pOwner->pTable, g_0000000141E53544);
    if (!pEntry)
        return;
    if (!pEntry->bValue)
        return;
    pThis->mw118 |= 0x400;
    pThis->mb1B0 = GetBool_1409BD8C0(pOwner->pTable, g_0000000141E533C4);
    pThis->mb1B1 = GetBool_1409BD8C0(pOwner->pTable, g_0000000141E53514);
    pThis->mb1A0 = static_cast<unsigned char>(sub_00000001409AE5C0(pOwner->pTable, g_0000000141E53464));
    pThis->mb1A1 = GetBool_1409BD8C0(pOwner->pTable, g_0000000141E533AC);
}
