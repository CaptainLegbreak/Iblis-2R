import sys; sys.path.insert(0,'/home/claude/v'); from al import *
B='''
struct Node_140132DA0
{
    void* p00;                              // 0x00
    Node_140132DA0* pNext;                  // 0x08
};

struct List_140132DA0
{
    Node_140132DA0* pHead;                  // 0x00
};

// Frees a singly linked list and its head.
// 0x0000000140132DA0
void sub_0000000140132DA0(List_140132DA0* pList)
{
    if (!pList)
        return;
    for (Node_140132DA0* pNode = pList->pHead; pNode;)
    {
        Node_140132DA0* pNext = pNode->pNext;
        GetAllocator()->Free(pNode);
        pNode = pNext;
    }
    sub_0000000140BB4BD0()->Free(pList);
}
'''
TEXTS=[HEAD+B];LAB=['a']
W=B.replace('''    for (Node_140132DA0* pNode = pList->pHead; pNode;)
    {
''','''    Node_140132DA0* pNode = pList->pHead;
    while (pNode)
    {
''')
TEXTS.append(HEAD+W);LAB.append('while')
