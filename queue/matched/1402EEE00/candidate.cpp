struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct Node_1402EEE00
{
    Node_1402EEE00* pNext;                  // 0x00
    Node_1402EEE00* pPrev;                  // 0x08
    char unk0x10[0x18];
};

struct List_1402EEE00
{
    char unk0x00[0x50];
    Node_1402EEE00* pHead;                  // 0x50
    Node_1402EEE00* pCurrent;               // 0x58
};

struct PlayerData_1402EEE00
{
    char unk0x00[0x30];
    List_1402EEE00* pList;                  // 0x38
};

struct Unit_1402EEE00
{
    int nUnitType;                          // 0x00
    char unk0x04[0x0C];
    PlayerData_1402EEE00* pPlayerData;      // 0x10
};

// Adds an empty node to the player's circular list, in front of its head (the first node becomes head and current).
// Null for anything but a player with a list.
// 0x00000001402EEE00
Node_1402EEE00* sub_00000001402EEE00(void* pGame, Unit_1402EEE00* pUnit)
{
    if (!pUnit || pUnit->nUnitType != 1 || !pUnit->pPlayerData)
        return nullptr;
    List_1402EEE00* pList = pUnit->pPlayerData->pList;
    if (!pList)
        return nullptr;
    sub_000000014075F1C0();
    Node_1402EEE00* pNode = (Node_1402EEE00*)reinterpret_cast<IAllocator*>((char*)&allocator)->Alloc(0x28, 0x10);
    memset(pNode, 0, sizeof(Node_1402EEE00));
    if (!pList->pCurrent)
    {
        pList->pCurrent = pNode;
        pList->pHead = pNode;
        pNode->pNext = pNode;
        pNode->pPrev = pNode;
        return pNode;
    }
    if (pList->pCurrent == pList->pHead)
        pList->pCurrent = pNode;
    pNode->pNext = pList->pHead;
    pNode->pPrev = pList->pHead->pPrev;
    pList->pHead->pPrev = pNode;
    pNode->pPrev->pNext = pNode;
    return pNode;
}
