#include "D2Assert.h"
typedef unsigned long long Size;
struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* slot0;
    void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
    void* slots[2];
    void (*Free)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct PetStates
{
    int* pData;                             // 0x00
    Size nCount;                            // 0x08
    Size nCapacity : 63;                    // 0x10
    Size bInline : 1;
};
void sub_000000014009C760(PetStates* self, Size count); // 0x000000014009C760
// iblis: differs the same function, seen through the types this unit names
inline void PushState(PetStates* self, const int& nValue)
{
    const Size nIndex = &nValue - self->pData;
    if (self->nCount == self->nCapacity)
        sub_000000014009C760(self, self->nCapacity + 1);
    int* pTo = self->pData + self->nCount;
    if (nIndex < self->nCount)
        *pTo = self->pData[nIndex];
    else
        *pTo = nValue;

    ++self->nCount;
}
struct Element_140472420
{
    void* pOwner;                           // 0x00
    PetStates tStates;                      // 0x08
    int aBuffer[10];                        // 0x20
    int n48;                                // 0x48
    short w4C;                              // 0x4C

    ~Element_140472420()
    {
        if (!tStates.bInline)
        {
            int* pMemory = tStates.pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
            tStates.pData = nullptr;
        }
    }
};
struct Array_140472420
{
    Element_140472420* pData;               // 0x00
    Size nCount;                            // 0x08
    Size nCapacity : 63;                    // 0x10
    Size bInline : 1;
};
Element_140472420* sub_0000000140472420(Array_140472420* pArray, void* pOwner);   // 0x0000000140472420

struct Record_1401B7560
{
    char unk0x000[0xA2];
    short nAuraState;                       // 0xA2
};
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390

struct Record_140180910
{
    char aData[0x1E];
    short nGroup;                           // 0x1E
    char unk0x20[0x24];
};
struct Table_140180910
{
    char aUnk000[0x290];
    Record_140180910* pRecords;             // 0x290
    Size nRecords;                          // 0x298
};
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
inline Table_140180910* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return (Table_140180910*)g_aDataTables[nVersion].pDataTables;
}
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
inline int DATATBLS_GetStateCount(unsigned char nVersion)
{
    return (int)DATATBLS_GetDataTables(nVersion)->nRecords;
}
__forceinline Record_140180910* DATATBLS_GetStateRecord(unsigned char nVersion, int nIndex)
{
    Table_140180910* pTable = DATATBLS_GetDataTables(nVersion);
    if (nIndex < 0 || (Size)nIndex >= pTable->nRecords)
        return nullptr;
    return &pTable->pRecords[nIndex];
}

struct PetAura
{
    void* p00;                              // 0x00
    char unk0x08[0xC];
    int nSkillId;                           // 0x14
    char unk0x18[0xC];
    unsigned char nKind;                    // 0x24
    bool bDone;                             // 0x25
};
struct PetAuras
{
    PetAura* pData;                         // 0x00
    Size nCount;                            // 0x08
};

// non-original name: any object with a destructor in scope (here an empty one) makes the compiler lay out the cold
// blocks (assert bodies) in the original's order. The original's own object isn't known.
struct ScopeObject
{
    ~ScopeObject() {}
};

// Lists the auras that a pet can give, each with the states that belong to it: its own state, or every state of its group.
// 0x000000014046E440
void sub_000000014046E440(unsigned char nVersion, PetAuras* pAuras, Array_140472420* pOut)
{
    ScopeObject tScope;   // non-original: no code, see ScopeObject
    for (Element_140472420* p = pOut->pData, *pEnd = pOut->pData + pOut->nCount; p != pEnd; ++p)
        p->~Element_140472420();
    pOut->nCount = 0;
    bool bGroups = false;
    for (PetAura* pAura = pAuras->pData, *pEnd = pAuras->pData + pAuras->nCount; pAura != pEnd; ++pAura)
    {
        if (pAura->nKind == 2 && !pAura->bDone)
        {
            pAura->p00 = nullptr;
            Record_1401B7560* pSkillsTxt = sub_0000000140067390(nVersion, pAura->nSkillId);
            if (!pSkillsTxt || pSkillsTxt->nAuraState < 0 || pSkillsTxt->nAuraState >= DATATBLS_GetStateCount(nVersion))
                continue;
            Record_140180910* pState = sub_0000000140180910(nVersion, pSkillsTxt->nAuraState);
            if (!pState)
                continue;
            Element_140472420* pElement = sub_0000000140472420(pOut, pAura);
            if (pState->nGroup)
            {
                pElement->n48 = pState->nGroup;
                bGroups = true;
            }
            else
            {
                PetStates* pStates = &pElement->tStates;
                const int nId = pSkillsTxt->nAuraState;
                PushState(pStates, nId);
            }

        }
    }
    if (!pOut->nCount || !bGroups)
        return;
    for (int nState = 0; nState < DATATBLS_GetStateCount(nVersion); ++nState)
    {
        Record_140180910* pState = DATATBLS_GetStateRecord(nVersion, nState);
        if (!pState || !pState->nGroup)
            continue;
        for (Element_140472420* p = pOut->pData, *pEnd = pOut->pData + pOut->nCount; p != pEnd; ++p)
        {
            if (p->n48 && pState->nGroup == p->n48)
                PushState(&p->tStates, +nState);

        }
    }
}
