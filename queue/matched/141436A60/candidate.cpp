// Appends a node to a singly linked list unless a node with the same name is already in it.
extern "C" int __cdecl strcmp(const char* pLeft, const char* pRight);
#pragma intrinsic(strcmp)

struct Node_141436A60
{
    const char* pName;
    Node_141436A60* pNext;
};

struct List_141436A60
{
    Node_141436A60* pHead;
};

// 0x0000000141436A60
bool sub_0000000141436A60(List_141436A60* pList, Node_141436A60* pNode)
{
    Node_141436A60* pEntry = pList->pHead;
    if (!pEntry)
    {
        pNode->pNext = pEntry;
        pList->pHead = pNode;
        return true;
    }

    Node_141436A60* pLast;
    do
    {
        if (!strcmp(pNode->pName, pEntry->pName))
            return false;
        pLast = pEntry;
        pEntry = pEntry->pNext;
    } while (pEntry);

    pLast->pNext = pNode;
    pNode->pNext = pEntry;
    return true;
}
