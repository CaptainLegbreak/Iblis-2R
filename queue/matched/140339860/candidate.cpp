struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct Node_140339860
{
    Node_140339860* pNext;                  // 0x00
    Node_140339860* pPrev;                  // 0x08
    char unk0x10[0x18];
};

struct List_140339860
{
    char unk0x00[0x50];
    Node_140339860* pHead;                  // 0x50
    Node_140339860* pCurrent;               // 0x58
};

struct PlayerData_140339860
{
    char unk0x00[0x38];
    List_140339860* pList;                  // 0x38
};

struct Unit_140339860
{
    int nUnitType;                          // 0x00
    char unk0x04[0x0C];
    PlayerData_140339860* pPlayerData;      // 0x10
};

// Adds an empty node to the player's circular list, in front of its head (the first node becomes head and current).
// Null for anything but a player with a list.
// 0x0000000140339860
Node_140339860* sub_0000000140339860(void* pGame, Unit_140339860* pUnit)
{
    if (!pUnit || pUnit->nUnitType != 1 || !pUnit->pPlayerData)
        return nullptr;
    List_140339860* pList = pUnit->pPlayerData->pList;
    if (!pList)
        return nullptr;
    sub_00000001407D0100();
    Node_140339860* pNode = (Node_140339860*)reinterpret_cast<IAllocator*>((char*)&allocator)->Alloc(0x28, 0x10);
    memset(pNode, 0, sizeof(Node_140339860));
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
