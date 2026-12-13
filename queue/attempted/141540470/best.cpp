typedef void* (*Alloc_141540470)(unsigned long long nSize);
extern Alloc_141540470 g_0000000141D653F8;   // 0x0000000141D653F8
void* sub_0000000141585E48(unsigned long long nSize);   // 0x0000000141585E48

struct Node_141540470
{
    Node_141540470* pLeft;
    Node_141540470* pParent;
    Node_141540470* pRight;
    char aValue[0x28];
};

struct Tree_141540470
{
    Node_141540470* pHead;

    Node_141540470* BuyNode();
};

// 0x0000000141540470
Node_141540470* Tree_141540470::BuyNode()
{
    Node_141540470* pNode = (Node_141540470*)(g_0000000141D653F8 ? g_0000000141D653F8(0x40) : sub_0000000141585E48(0x40));
    pNode->pLeft = pHead;
    pNode->pParent = pHead;
    pNode->pRight = pHead;
    return pNode;
}
