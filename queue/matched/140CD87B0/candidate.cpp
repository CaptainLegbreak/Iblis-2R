struct sub_0000000140CD87B0_Entry
{
    unsigned char aUnknown00[8];
    volatile int nValue;
};

struct sub_0000000140CD87B0_Index
{
    unsigned char aUnknown00[8];
    int nValue;
};

struct sub_0000000140CD87B0_Node
{
    unsigned char aUnknown00[8];
    sub_0000000140CD87B0_Entry* pState;
    sub_0000000140CD87B0_Index* pIndex;

    bool IsEmpty() const
    {
        return pState != nullptr ? pState->nValue == 0 : true;
    }
};

struct sub_0000000140CD87B0_Handle
{
    sub_0000000140CD87B0_Node* pNode;
};

// 0x0000000140CD87B0
bool sub_0000000140CD87B0(void* pContext, const sub_0000000140CD87B0_Handle* pHandle, int* pIndex)
{
    if (pHandle->pNode == nullptr)
    {
        return false;
    }
    if (pHandle->pNode->IsEmpty())
    {
        return false;
    }
    const sub_0000000140CD87B0_Index* pEntry = pHandle->pNode->pIndex;
    if (pEntry == nullptr || pEntry->nValue == -1)
    {
        return false;
    }
    *pIndex = pEntry->nValue;
    return true;
}
