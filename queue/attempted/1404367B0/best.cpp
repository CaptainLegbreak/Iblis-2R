struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141D0B100[];   // 0x0000000141D0B100
void sub_00000001407D0100();   // 0x00000001407D0100
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct Unit_1404367B0
{
    int nUnitType;                          // 0x000
    char unk0x004[0x12C];
    int nListSlot;                          // 0x130
};

struct List_1404367B0;

struct Node_1404367B0
{
    Unit_1404367B0* pUnit;                  // 0x00
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    Node_1404367B0* pPrev;                  // 0x10
    List_1404367B0* pOwner;                 // 0x18
};

struct List_1404367B0
{
    void* pFirst;                           // 0x00
    char unk0x08[0x08];
    Node_1404367B0* pLast;                  // 0x10
};

struct Manager_1404367B0
{
    char unk0x0000[0x21E0];
    List_1404367B0* aLists[8];              // 0x21E0
};

inline bool IsPlayerOrMonster_1404367B0(Unit_1404367B0* pUnit)
{
    switch (pUnit->nUnitType)
    {
    case 0:
    case 1:
        return true;
    }
    return false;
}

// Puts a player or monster unit that is not in a list yet (slot 11) into list nSlot of the manager, at its end.
// 0x00000001404367B0
void sub_00000001404367B0(Manager_1404367B0* pManager, Unit_1404367B0* pUnit, int nUnused, int nSlot)
{
    if (!pManager)
        return;
    if (!pUnit || pUnit->nListSlot != 11 || nSlot >= 8)
        return;
    List_1404367B0* pList = pManager->aLists[nSlot];
    if (!IsPlayerOrMonster_1404367B0(pUnit))
        return;
    if (pList && pList->pFirst)
    {
        sub_00000001407D0100();
        Node_1404367B0* pNode = (Node_1404367B0*)reinterpret_cast<IAllocator*>(g_0000000141D0B100)->Alloc(0x20, 0x10);
        memset(pNode, 0, sizeof(Node_1404367B0));
        pNode->pUnit = pUnit;
        pNode->n08 = 0;
        pNode->pPrev = pList->pLast;
        pNode->pOwner = pList;
        if (pList->pLast)
            *(Node_1404367B0**)&pList->pLast->pOwner = pNode;
        pList->pLast = pNode;
        pUnit->nListSlot = nSlot;
    }
}
