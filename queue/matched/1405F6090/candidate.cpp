struct sub_1405F6090_Node
{
    char pad0[0x10];
    sub_1405F6090_Node* pNext;
    char pad18[0x8];
    int nCount;
};

// 0x00000001405F6090
int sub_00000001405F6090(sub_1405F6090_Node* pNode)
{
    return pNode->nCount + (pNode->pNext ? sub_00000001405F6090(pNode->pNext) : 0);
}
