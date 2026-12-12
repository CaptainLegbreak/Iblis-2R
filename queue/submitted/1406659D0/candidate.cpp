struct sub_1406659D0_Node
{
    char pad0[0x10];
    sub_1406659D0_Node* pNext;
    char pad18[0x8];
    int nCount;
};

// 0x00000001406659D0
int sub_00000001406659D0(sub_1406659D0_Node* pNode)
{
    return pNode->nCount + (pNode->pNext ? sub_00000001406659D0(pNode->pNext) : 0);
}
