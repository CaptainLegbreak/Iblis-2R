struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

struct Allocator_140288C20
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);              // 0x20
};

// One entry of the list.
struct Node_140288C20
{
    int nKey;                           // 0x00
    int nId;                            // 0x04
    char pad08[0x08];
    Node_140288C20* pNext;              // 0x10
};

// A list owner checked by its magic number.
struct List_140288C20
{
    unsigned int nMagic;                // 0x00
    char pad04[0x4C];
    Node_140288C20* pHead;              // 0x50
    Node_140288C20* pTail;              // 0x58
    int nKeyed;                         // 0x60
};

// Unlinks and frees the entry with the id and key; returns whether it was found.
// 0x0000000140288C20
int sub_0000000140288C20(List_140288C20* pList, int nId, int nKey)
{
    if (!pList || pList->nMagic != 0x1020304)
        return 0;
    Node_140288C20* pPrev = 0;
    for (Node_140288C20* pNode = pList->pHead; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nId && pNode->nKey == nKey)
        {
            Node_140288C20* pNext = pNode->pNext;
            if (!pPrev)
            {
                pList->pHead = pNext;
                if (!pNext)
                    pList->pTail = pNext;
            }
            else
            {
                pPrev->pNext = pNext;
                if (!pNext)
                    pList->pTail = pPrev;
            }
            if (pNode->nKey)
                --pList->nKeyed;
            sub_00000001407D0100();
            reinterpret_cast<Allocator_140288C20*>((char*)&allocator)->Free(pNode);
            return 1;
        }
        pPrev = pNode;
    }
    return 0;
}
