typedef void* (*Alloc_1414B1E30)(unsigned long long nSize);
extern Alloc_1414B1E30 g_0000000141C761F8;   // 0x0000000141C761F8
void* sub_00000001414F7728(unsigned long long nSize);   // 0x00000001414F7728

struct Node_1414B1E30
{
    Node_1414B1E30* pLeft;
    Node_1414B1E30* pParent;
    Node_1414B1E30* pRight;
    char aValue[0x28];
};

struct Tree_1414B1E30
{
    Node_1414B1E30* pHead;

    Node_1414B1E30* BuyNode();
};

// 0x00000001414B1E30
Node_1414B1E30* Tree_1414B1E30::BuyNode()
{
    Node_1414B1E30* pNode = (Node_1414B1E30*)(g_0000000141C761F8 ? g_0000000141C761F8(0x40) : sub_00000001414F7728(0x40));
    pNode->pLeft = pHead;
    pNode->pParent = pHead;
    pNode->pRight = pHead;
    return pNode;
}
