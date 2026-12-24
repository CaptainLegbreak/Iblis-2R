struct sub_0000000140CD8700_Entry
{
    unsigned char aUnknown00[8];
    volatile int nValue;
};

struct sub_0000000140CD8700_Index
{
    unsigned char aUnknown00[0xC];
    int nValue;
};

struct sub_0000000140CD8700_Node
{
    unsigned char aUnknown00[8];
    sub_0000000140CD8700_Entry* pState;
    sub_0000000140CD8700_Index* pIndex;

    bool IsEmpty() const
    {
        return pState != nullptr ? pState->nValue == 0 : true;
    }
};

struct sub_0000000140CD8700_Handle
{
    sub_0000000140CD8700_Node* pNode;
};

// 0x0000000140CD8700
bool sub_0000000140CD8700(void* pContext, const sub_0000000140CD8700_Handle* pHandle, int* pIndex)
{
    if (pHandle->pNode == nullptr)
    {
        return false;
    }
    if (pHandle->pNode->IsEmpty())
    {
        return false;
    }
    const sub_0000000140CD8700_Index* pEntry = pHandle->pNode->pIndex;
    if (pEntry == nullptr)
    {
        return false;
    }
    *pIndex = pEntry->nValue;
    return true;
}
