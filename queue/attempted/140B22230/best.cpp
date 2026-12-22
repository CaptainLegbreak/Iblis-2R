// An intrusive list link: the previous link, and the next object (bit 0 set: the list's end, untagged).
struct Link_140B22230
{
    Link_140B22230* pPrev;   // 0x00
    char* pNext;             // 0x08

    Link_140B22230* NextLink()
    {
        char* pObject = pNext;
        if (((unsigned long long)pObject & 1) || !pObject)
            return (Link_140B22230*)((unsigned long long)pObject & ~1ull);
        int nOffset = (int)(long long)this - (int)(long long)pPrev->pNext;
        return (Link_140B22230*)(pObject + nOffset);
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

struct Node_140B22230
{
    Link_140B22230 tLink;   // 0x00
};

struct List_140B22230
{
    void* pUnknown00;                // 0x00
    Link_140B22230 tTerminator;      // 0x08

    Link_140B22230* LinkOf(Node_140B22230* pNode) { return pNode ? &pNode->tLink : &tTerminator; }
    void UnlinkAll();
};

namespace
{
// The list's first node, or null when the end link points straight at the list's end.
// 0x0000000140239E10
__declspec(noinline) Node_140B22230* sub_0000000140239E10(List_140B22230* pList)
{
    char* pNext = pList->tTerminator.pNext;
    int bEnd = ((unsigned long long)pNext & 1) || !pNext;
    Node_140B22230* pNode = nullptr;
    if (!bEnd)
        pNode = (Node_140B22230*)pNext;
    return pNode;
}
}

// Takes every node off the list, then detaches the list's own end link.
// 0x0000000140B22230
void List_140B22230::UnlinkAll()
{
    Node_140B22230* pNode;
    while ((pNode = sub_0000000140239E10(this)) != nullptr)
        LinkOf(pNode)->Unlink();
    tTerminator.Unlink();
}
