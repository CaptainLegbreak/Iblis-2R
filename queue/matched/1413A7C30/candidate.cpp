// Appends a node to a singly linked list unless a node with the same name is already in it.
extern "C" int __cdecl strcmp(const char* pLeft, const char* pRight);
#pragma intrinsic(strcmp)

struct Node_1413A7C30
{
    const char* pName;
    Node_1413A7C30* pNext;
};

struct List_1413A7C30
{
    Node_1413A7C30* pHead;
};

// 0x00000001413A7C30
bool sub_00000001413A7C30(List_1413A7C30* pList, Node_1413A7C30* pNode)
{
    Node_1413A7C30* pEntry = pList->pHead;
    if (!pEntry)
    {
        pNode->pNext = pEntry;
        pList->pHead = pNode;
        return true;
    }

    Node_1413A7C30* pLast;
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
