struct D2GameStrc;
struct IAllocator_415AEB00
{
    virtual void Slot00();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);       // 0x20
};
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct InactiveItemNode
{
    void* p00;                              // 0x00
    InactiveItemNode* pNext;                // 0x08
};
struct InactiveData
{
    void* p00;                              // 0x00
    void* pBuffer;                          // 0x08
};
struct InactiveMonsterNode
{
    char unk0x00[8];
    int dwClassId;                          // 0x08
    int dwUnitId;                           // 0x0C
    char unk0x10[0x10];
    InactiveItemNode* pItems;               // 0x20
    struct InactiveData* pInner;            // 0x28
    char unk0x30[0xB0 - 0x30];
    InactiveMonsterNode* pNext;             // 0xB0
};
struct InactiveRoomNode
{
    char unk0x00[0x10];
    InactiveMonsterNode* pMonsters;         // 0x10
    void* pUnits;                           // 0x18
    InactiveRoomNode* pNext;                // 0x20
};
struct D2GameStrc
{
    char unk0x000[0x1B0];
    InactiveRoomNode** pInactiveUnitList;   // 0x1B0
};

inline void HeapFree(void* pMemory)
{
    sub_000000014075F1C0();
    reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Free(pMemory);
}

inline void FreeInactiveRecord(D2GameStrc* pGame, InactiveMonsterNode* pRecord)
{
    InactiveData* pInner = pRecord->pInner;
    if (pInner)
    {
        sub_000000014075F1C0();
        if (pInner->pBuffer)
            reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Free(pInner->pBuffer);
        HeapFree(pInner);
    }
    HeapFree(pRecord);
}

inline void FreeInactiveItems(D2GameStrc* pGame, InactiveItemNode* pItem)
{
    while (pItem)
    {
        InactiveItemNode* pNext = pItem->pNext;
        HeapFree(pItem);
        pItem = pNext;
    }
}

// Drops the record of the first monster of a class that waits in one of the act's rooms that aren't active.
inline int RemoveMonster(D2GameStrc* pGame, unsigned short nClassId, int nAct)
{
    for (InactiveRoomNode* pRoom = pGame->pInactiveUnitList[nAct]; pRoom; pRoom = pRoom->pNext)
    {
        InactiveMonsterNode* pPrevious = nullptr;
        for (InactiveMonsterNode* pNode = pRoom->pMonsters; pNode; pNode = pNode->pNext)
        {
            if (pNode->dwClassId == nClassId)
            {
                InactiveMonsterNode* pNext = pNode->pNext;
                if (pNode == pRoom->pMonsters)
                    pRoom->pMonsters = pNext;
                else
                    pPrevious->pNext = pNext;
                FreeInactiveItems(pGame, pNode->pItems);
                FreeInactiveRecord(pGame, pNode);
                return true;
            }
            pPrevious = pNode;
        }
    }
    return false;
}

// The same by unit type; every caller asks for a monster.
// 0x00000001403307F0
void sub_00000001403307F0(D2GameStrc* pGame, unsigned short nUnitType, unsigned short nClassId, unsigned char nAct)
{
    switch (nUnitType)
    {
    case 1:
        RemoveMonster(pGame, nClassId, nAct);
        break;
    default:
        __assume(0);
    }
}
