struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct Allocator_140241CF0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);              // 0x20
};

// One entry of the list.
struct Node_140241CF0
{
    int nKey;                           // 0x00
    int nId;                            // 0x04
    char pad08[0x08];
    Node_140241CF0* pNext;              // 0x10
};

// A list owner checked by its magic number.
struct List_140241CF0
{
    unsigned int nMagic;                // 0x00
    char pad04[0x4C];
    Node_140241CF0* pHead;              // 0x50
    Node_140241CF0* pTail;              // 0x58
    int nKeyed;                         // 0x60
};

// Unlinks and frees the entry with the id and key; returns whether it was found.
// 0x0000000140241CF0
int sub_0000000140241CF0(List_140241CF0* pList, int nId, int nKey)
{
    if (!pList || pList->nMagic != 0x1020304)
        return 0;
    Node_140241CF0* pPrev = 0;
    for (Node_140241CF0* pNode = pList->pHead; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nId && pNode->nKey == nKey)
        {
            Node_140241CF0* pNext = pNode->pNext;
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
            sub_000000014075F1C0();
            reinterpret_cast<Allocator_140241CF0*>((char*)&allocator)->Free(pNode);
            return 1;
        }
        pPrev = pNode;
    }
    return 0;
}
