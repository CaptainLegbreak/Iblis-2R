// An intrusive list link: the previous link, and the next object (bit 0 set: the list's end, untagged).
struct Link_140AA8360
{
    Link_140AA8360* pPrev;   // 0x00
    char* pNext;             // 0x08

    Link_140AA8360* NextLink()
    {
        char* pObject = pNext;
        if (((unsigned long long)pObject & 1) || !pObject)
            return (Link_140AA8360*)((unsigned long long)pObject & ~1ull);
        int nOffset = (int)(long long)this - (int)(long long)pPrev->pNext;
        return (Link_140AA8360*)(pObject + nOffset);
    }

    void Unlink()
    {
        if (pPrev)
        {
            NextLink()->pPrev = pPrev;
            pPrev->pNext = pNext;
            pPrev = nullptr;
            pNext = nullptr;
        }
    }
};

struct Node_140AA8360
{
    Link_140AA8360 tLink;   // 0x00
};

struct List_140AA8360
{
    void* pUnknown00;                // 0x00
    Link_140AA8360 tTerminator;      // 0x08

    Link_140AA8360* LinkOf(Node_140AA8360* pNode) { return pNode ? &pNode->tLink : &tTerminator; }
    void UnlinkAll();
};

namespace
{
// The list's first node, or null when the end link points straight at the list's end.
// 0x00000001401F5160
__declspec(noinline) Node_140AA8360* sub_00000001401F5160(List_140AA8360* pList)
{
    char* pNext = pList->tTerminator.pNext;
    int bEnd = ((unsigned long long)pNext & 1) || !pNext;
    Node_140AA8360* pNode = nullptr;
    if (!bEnd)
        pNode = (Node_140AA8360*)pNext;
    return pNode;
}
}

// Takes every node off the list, then detaches the list's own end link.
// 0x0000000140AA8360
void List_140AA8360::UnlinkAll()
{
    Node_140AA8360* pNode;
    while ((pNode = sub_00000001401F5160(this)) != nullptr)
        LinkOf(pNode)->Unlink();
    tTerminator.Unlink();
}
