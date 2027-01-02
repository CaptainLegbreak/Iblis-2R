#include "D2Assert.h"

struct HeapInit_14075F1C0;
struct IAllocator_415AEB00;
struct Allocator_140330390
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);       // slot 4
};
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

struct D2DataTablesStrc
{
    char pad0000[0x108];
    int actCount;                           // 0x0108
    char pad010C[0x1468 - 0x10C];
    int nLevelsTxtRecordCount;              // 0x1468
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

struct Array_140078550
{
    char aData[0x60];
};
struct Object_140078550
{
    char aData[0x78];
    ~Object_140078550();   // 0x0000000140078550
};
// A level's monster region.
struct MonsterRegion_1402C1060
{
    char pad000[0x2F0];
    Object_140078550 tSpawns;               // 0x2F0
};
struct CollisionNode_1402C1060
{
    char pad00[0x10];
    CollisionNode_1402C1060* pNext;         // 0x10
};
struct ObjectControl_1402C1060
{
    char pad0000[0x28];
    void* apShrines[8];                     // 0x0028
    void* apLevels[0x419];                  // 0x0068
    CollisionNode_1402C1060* pFirstNode;    // 0x2130
};
struct Quest_1402C1060
{
    char pad000[0x310];
    Quest_1402C1060* pNext;                 // 0x310
};
struct QuestFlags_1402C1060
{
    void* pBuffer;                          // 0x00
};
struct QuestTimer_1402C1060
{
    char pad00[0x18];
    QuestTimer_1402C1060* pNext;            // 0x18
};
struct QuestControl_1402C1060
{
    Quest_1402C1060* pFirstQuest;           // 0x00
    char pad08[8];
    QuestFlags_1402C1060* pFlags;           // 0x10
    QuestTimer_1402C1060* pFirstTimer;      // 0x18
};
struct Inventory;
struct Owner_14036FA00;
struct Obj_14023DF70;
struct Object_140078490
{
    void* pVtblOrHeader;                    // 0x00
    Inventory* pInventory;                  // 0x08
    char pad10[0x68];
};
struct PartyMember_1402C1060
{
    char pad00[8];
    PartyMember_1402C1060* pNext;           // 0x08
};
struct Party_1402C1060
{
    char pad00[8];
    PartyMember_1402C1060* pFirstMember;    // 0x08
    Party_1402C1060* pNext;                 // 0x10
};
struct PartyControl_1402C1060
{
    char pad00[8];
    Party_1402C1060* pFirstParty;           // 0x08
};
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char pad004[0x624];
    D2ClientStrc* pListNext;                // 0x628
};
struct Act_1401F71D0;
void sub_0000000140078490(Object_140078490* pThis);   // 0x0000000140078490
inline void DestroyRange(Object_140078490* pFirst, Object_140078490* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140078490(pFirst);
}
struct Vector_1402C1060
{
    Object_140078490* pData;                // 0x00
    unsigned long long nCount;              // 0x08

    Object_140078490* begin() { return pData; }
    Object_140078490* end() { return pData + nCount; }
    void clear()
    {
        DestroyRange(begin(), end());
        nCount = 0;
    }
};
struct List_1400782B0
{
    char aData[0x18];
};
struct D2GameStrc
{
    char pad0000[0x106];
    unsigned char nItemsTxtVersion;         // 0x00106
    char pad0107[0x31];
    D2ClientStrc* pClientList;              // 0x00138
    char pad0140[0x50];
    Act_1401F71D0** actII;                 // 0x00190
    char pad0198[0x38];
    MonsterRegion_1402C1060* apMonsterRegions[0x400];   // 0x001D0
    ObjectControl_1402C1060* pObjectControl;   // 0x021D0
    QuestControl_1402C1060* pQuestControl;  // 0x021D8
    char pad21E0[0x3838 - 0x21E0];
    Vector_1402C1060 tVendorInventories;    // 0x03838
    char pad3848[0x5660 - 0x3848];
    PartyControl_1402C1060* pPartyControl;  // 0x05660
    char pad5668[0x5808 - 0x5668];
    List_1400782B0 tList;                   // 0x05808
    char pad5820[0x17AD8 - 0x5820];
    void* p17AD8;                           // 0x17AD8
};
struct Slot_14009DE20
{
    D2GameStrc* aEntries[8];                // 0x00
};
extern Slot_14009DE20 g_0000000141DEC970[0x80];   // 0x0000000141DEC970

void sub_00000001400782B0(List_1400782B0* pList);   // 0x00000001400782B0
void sub_00000001403479A0(D2GameStrc* pGame, Inventory* pInventory);   // 0x00000001403479A0
Obj_14023DF70* sub_000000014036FA00(Owner_14036FA00* pOwner);   // 0x000000014036FA00
void sub_0000000140078490(Object_140078490* pThis);   // 0x0000000140078490
void sub_00000001402E7B40(unsigned int nClientId);   // 0x00000001402E7B40
struct Object_1402EA930;
void sub_00000001402EA930(void* pDeleter, Object_1402EA930* pObject);   // 0x00000001402EA930
void sub_00000001402EDDF0(D2GameStrc* pGame);   // 0x00000001402EDDF0
void SUNITINACTIVE_FreeInactiveUnitLists(D2GameStrc* pGame);   // 0x0000000140330390
void sub_00000001402EBF60(D2GameStrc* pGame);   // 0x00000001402EBF60
void sub_00000001401F71D0(void* pUnused, Act_1401F71D0* pAct);   // 0x00000001401F71D0

inline Allocator_140330390* GetPool()
{
    sub_000000014075F1C0();
    return reinterpret_cast<Allocator_140330390*>((char*)&allocator);
}
inline void FOG_Free(void* pMemory)
{
    GetPool()->Free(pMemory);
}
inline void FOG_FreeChecked(void* const& pMemory)
{
    sub_000000014075F1C0();
    if (pMemory)
        reinterpret_cast<Allocator_140330390*>((char*)&allocator)->Free(pMemory);
}
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline void GAME_RemoveFromTable(D2GameStrc* pGame)
{
    D2GameStrc** apGames = reinterpret_cast<D2GameStrc**>(g_0000000141DEC970);
    for (int i = 0; i < 1024; ++i)
        if (apGames[i] == pGame)
            apGames[i] = nullptr;
}
struct MonsterRegionData_1402C1060 : MonsterRegion_1402C1060 { };
inline void MONSTERREGION_Free(MonsterRegion_1402C1060* pRegion)
{
    sub_000000014075F1C0();
    pRegion->~MonsterRegion_1402C1060();
    reinterpret_cast<Allocator_140330390*>((char*)&allocator)->Free(pRegion);
}
inline void MONSTERREGION_FreeAll(unsigned char nVersion, D2GameStrc* pGame)
{
    MonsterRegion_1402C1060** ppRegions = pGame->apMonsterRegions + 1;
    for (int i = 1; i < DATATBLS_GetDataTables(nVersion)->nLevelsTxtRecordCount; ++i)
    {
        MonsterRegion_1402C1060* pRegion = *ppRegions;
        if (pRegion)
            MONSTERREGION_Free(pRegion);
        ++ppRegions;
    }
}
inline void OBJECTCONTROL_Free(D2GameStrc* pGame)
{
    ObjectControl_1402C1060* pControl = pGame->pObjectControl;
    if (!pControl)
        return;
    CollisionNode_1402C1060* pNode = pControl->pFirstNode;
    while (pNode)
    {
        CollisionNode_1402C1060* pNext = pNode->pNext;
        FOG_Free(pNode);
        pNode = pNext;
    }
    pControl->pFirstNode = nullptr;
    for (int i = 1; i < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nLevelsTxtRecordCount; ++i)
        FOG_FreeChecked(pControl->apLevels[i]);
    for (int i = 0; i < 8; ++i)
        if (pControl->apShrines[i])
            FOG_FreeChecked(pControl->apShrines[i]);
    FOG_FreeChecked(reinterpret_cast<void* const&>(pGame->pObjectControl));
}
inline void QUESTS_Free(D2GameStrc* pGame)
{
    QuestControl_1402C1060* pControl = pGame->pQuestControl;
    if (!pControl)
        return;
    Quest_1402C1060* pQuest = pControl->pFirstQuest;
    while (pQuest)
    {
        Quest_1402C1060* pNext = pQuest->pNext;
        FOG_Free(pQuest);
        pQuest = pNext;
    }
    QuestTimer_1402C1060* pTimer = pControl->pFirstTimer;
    while (pTimer)
    {
        QuestTimer_1402C1060* pNext = pTimer->pNext;
        FOG_Free(pTimer);
        pTimer = pNext;
    }
    QuestFlags_1402C1060* pFlags = pControl->pFlags;
    if (pFlags)
    {
        FOG_FreeChecked(pFlags->pBuffer);
        FOG_Free(pFlags);
    }
    FOG_Free(pControl);
}
inline void VENDORS_Free(D2GameStrc* pGame)
{
    Object_140078490* p = pGame->tVendorInventories.pData;
    for (unsigned long long n = pGame->tVendorInventories.nCount; n; --n, ++p)
    {
        sub_00000001403479A0(pGame, p->pInventory);
        sub_000000014036FA00(reinterpret_cast<Owner_14036FA00*>(p));
    }
    pGame->tVendorInventories.clear();
}
inline void CLIENTS_FreeAll(D2GameStrc* pGame)
{
    D2ClientStrc* pClient = pGame->pClientList;
    while (pClient)
    {
        D2ClientStrc* pThis = pClient;
        pClient = pClient->pListNext;
        sub_00000001402E7B40(pThis->nClientId);
        sub_00000001402EA930(sub_000000014075F1C0(), reinterpret_cast<Object_1402EA930*>(pThis));
    }
}
inline void PARTIES_Free(D2GameStrc* pGame)
{
    PartyControl_1402C1060* pControl = pGame->pPartyControl;
    if (!pControl)
        return;
    Party_1402C1060* pParty = pControl->pFirstParty;
    while (pParty)
    {
        PartyMember_1402C1060* pMember = pParty->pFirstMember;
        Party_1402C1060* pNextParty = pParty->pNext;
        while (pMember)
        {
            PartyMember_1402C1060* pNext = pMember->pNext;
            FOG_Free(pMember);
            pMember = pNext;
        }
        FOG_Free(pParty);
        pParty = pNextParty;
    }
    FOG_Free(pControl);
    pGame->pPartyControl = nullptr;
}
inline void ACTS_Free(D2GameStrc* pGame)
{
    for (int i = 0; i < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->actCount; ++i)
    {
        if (pGame->actII[i])
        {
            sub_00000001401F71D0(nullptr, pGame->actII[i]);
            pGame->actII[i] = nullptr;
        }
    }
}

// Frees everything that a game holds: its monster regions, objects, quests, vendors, clients, units, parties and acts.
// 0x00000001402C1060
void sub_00000001402C1060(D2GameStrc* pEntry, D2GameStrc* pGame)
{
    sub_00000001400782B0(&pGame->tList);
    pGame->p17AD8 = nullptr;
    GAME_RemoveFromTable(pEntry);
    MONSTERREGION_FreeAll(pGame->nItemsTxtVersion, pGame);
    OBJECTCONTROL_Free(pGame);
    QUESTS_Free(pGame);
    VENDORS_Free(pGame);
    CLIENTS_FreeAll(pGame);
    sub_00000001402EDDF0(pGame);
    SUNITINACTIVE_FreeInactiveUnitLists(pGame);
    sub_00000001402EBF60(pGame);
    PARTIES_Free(pGame);
    ACTS_Free(pGame);
}
