struct sub_0000000140D5C960_Entry
{
    unsigned char aUnknown00[8];
    volatile int nValue;
};

struct sub_0000000140D5C960_Index
{
    unsigned char aUnknown00[0xC];
    int nValue;
};

struct sub_0000000140D5C960_Node
{
    unsigned char aUnknown00[8];
    sub_0000000140D5C960_Entry* pState;
    sub_0000000140D5C960_Index* pIndex;

    bool IsEmpty() const
    {
        return pState != nullptr ? pState->nValue == 0 : true;
    }
};

struct sub_0000000140D5C960_Handle
{
    sub_0000000140D5C960_Node* pNode;
};

// 0x0000000140D5C960
bool sub_0000000140D5C960(void* pContext, const sub_0000000140D5C960_Handle* pHandle, int* pIndex)
{
    if (pHandle->pNode == nullptr)
    {
        return false;
    }
    if (pHandle->pNode->IsEmpty())
    {
        return false;
    }
    const sub_0000000140D5C960_Index* pEntry = pHandle->pNode->pIndex;
    if (pEntry == nullptr)
    {
        return false;
    }
    *pIndex = pEntry->nValue;
    return true;
}
