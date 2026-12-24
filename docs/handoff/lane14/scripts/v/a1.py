import sys; sys.path.insert(0,'/home/claude/v'); from al import *
B='''
struct Node_140111680
{
    void* p00;                              // 0x00
    Node_140111680* pNext;                  // 0x08
};

struct List_140111680
{
    Node_140111680* pHead;                  // 0x00
};

// Frees a singly linked list and its head.
// 0x0000000140111680
void sub_0000000140111680(List_140111680* pList)
{
    if (!pList)
        return;
    for (Node_140111680* pNode = pList->pHead; pNode;)
    {
        Node_140111680* pNext = pNode->pNext;
        GetAllocator()->Free(pNode);
        pNode = pNext;
    }
    sub_0000000140B3AC60()->Free(pList);
}
'''
TEXTS=[HEAD+B];LAB=['a']
W=B.replace('''    for (Node_140111680* pNode = pList->pHead; pNode;)
    {
''','''    Node_140111680* pNode = pList->pHead;
    while (pNode)
    {
''')
TEXTS.append(HEAD+W);LAB.append('while')
