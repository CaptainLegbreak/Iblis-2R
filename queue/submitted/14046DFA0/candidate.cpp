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
    bool bTakesPlayers;                     // 0x4C
    bool bTakesOwnerPets;                   // 0x4D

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
    char unk0x000[0x27];
    unsigned char nFlags27;                // 0x27
    char unk0x028[0xA0 - 0x28];
    short nState;                           // 0xA0: the state that the aura gives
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

struct D2UnitStrc;
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
void sub_0000000140472380(Array_140472420* pArray);   // 0x0000000140472380
// iblis: differs the same array under the type name this unit uses
unsigned int sub_0000000140255660(D2UnitStrc* pUnit, int nState);   // 0x0000000140255660

struct alignas(16) Slots_14046DFA0 : Array_140472420
{
    alignas(8) char aLocal[10 * sizeof(Element_140472420)];   // 0x18

    Slots_14046DFA0()
    {
        nCount = 0;
        pData = (Element_140472420*)aLocal;
        nCapacity = 10;
        bInline = 1;
    }
    ~Slots_14046DFA0() { sub_0000000140472380(this); }
};
struct AiPetTargetSearch
{
    Array_140472420* pSlots;                // 0x00
    D2UnitStrc* pSelf;                      // 0x08
    D2UnitStrc* pOwner;                     // 0x10
    bool bOwnerPets;                        // 0x18
};
void sub_000000014046DD80(D2GameStrc* pGame, D2UnitStrc* pUnit, AiPetTargetSearch* pSearch);   // 0x000000014046DD80
void sub_0000000140332C30(D2GameStrc* pGame, D2UnitStrc* pUnit, void (*pfCallback)(D2GameStrc*, D2UnitStrc*, AiPetTargetSearch*), AiPetTargetSearch* pSearch);   // 0x0000000140332C30
// iblis: differs the callback is written with the types its caller passes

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

__forceinline bool AIPET_IsInNoState(D2UnitStrc* pUnit, const PetStates& tStates)
{
    for (const int *p = tStates.pData, *pEnd = tStates.pData + tStates.nCount; p != pEnd; ++p)
        if (sub_0000000140255660(pUnit, *p))
            return false;
    return true;
}

// Finds a target for each aura of a pet that needs one: the pet itself where it lacks the aura's states, else a unit nearby.
// 0x000000014046DFA0
void sub_000000014046DFA0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOwner, PetAuras* pAuras)
{
    Slots_14046DFA0 tSlots;
    bool bGroups = false;
    bool bPlayers = false;
    bool bOwnerPets = false;
    for (PetAura* pAura = pAuras->pData, *pEnd = pAuras->pData + pAuras->nCount; pAura != pEnd; ++pAura)
    {
        if (pAura->nKind == 1 && !pAura->bDone)
        {
            pAura->p00 = nullptr;
            Record_1401B7560* pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, pAura->nSkillId);
            if (!pSkillsTxt || pSkillsTxt->nState < 0 || pSkillsTxt->nState >= DATATBLS_GetStateCount(pGame->nItemsTxtVersion))
                continue;
            Record_140180910* pState = sub_0000000140180910(pGame->nItemsTxtVersion, pSkillsTxt->nState);
            if (!pState)
                continue;
            Element_140472420* pSlot = sub_0000000140472420(&tSlots, pAura);
            if (pSkillsTxt->nFlags27 & 4)
            {
                pSlot->bTakesPlayers = true;
                bPlayers = true;
            }
            if (pSkillsTxt->nFlags27 & 2)
            {
                pSlot->bTakesOwnerPets = true;
                bOwnerPets = true;
            }
            if (pState->nGroup)
            {
                pSlot->n48 = pState->nGroup;
                bGroups = true;
            }
            else
            {
                PetStates* pStates = &pSlot->tStates;
                const int nId = pSkillsTxt->nState;
                PushState(pStates, nId);
            }
        }
    }
    if (tSlots.nCount == 0)
        return;
    if (bGroups)
    {
        for (int nState = 0; nState < DATATBLS_GetStateCount(pGame->nItemsTxtVersion); ++nState)
        {
            Record_140180910* pState = DATATBLS_GetStateRecord(pGame->nItemsTxtVersion, nState);
            if (!pState || !pState->nGroup)
                continue;
            for (Element_140472420* p = tSlots.pData, *pEnd = tSlots.pData + tSlots.nCount; p != pEnd; ++p)
                if (p->n48 && pState->nGroup == p->n48)
                    PushState(&p->tStates, +nState);
        }
    }
    unsigned int nFound = 0;
    for (Element_140472420* p = tSlots.pData, *pEnd = tSlots.pData + tSlots.nCount; p != pEnd; ++p)
    {
        if (AIPET_IsInNoState(pUnit, p->tStates))
        {
            *(D2UnitStrc**)p->pOwner = pUnit;
            ++nFound;
        }
    }
    if (nFound == tSlots.nCount)
        return;
    if (bPlayers && pOwner)
    {
        AiPetTargetSearch tSearch;
        tSearch.pSlots = &tSlots;
        tSearch.pSelf = pUnit;
        tSearch.pOwner = pOwner;
        tSearch.bOwnerPets = bOwnerPets;
        sub_0000000140332C30(pGame, pOwner, sub_000000014046DD80, &tSearch);
    }
}
