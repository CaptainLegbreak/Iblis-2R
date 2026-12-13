struct sub_0000000140D5CA10_Entry
{
    unsigned char aUnknown00[8];
    volatile int nValue;
};

struct sub_0000000140D5CA10_Index
{
    unsigned char aUnknown00[8];
    int nValue;
};

struct sub_0000000140D5CA10_Node
{
    unsigned char aUnknown00[8];
    sub_0000000140D5CA10_Entry* pState;
    sub_0000000140D5CA10_Index* pIndex;

    bool IsEmpty() const
    {
        return pState != nullptr ? pState->nValue == 0 : true;
    }
};

struct sub_0000000140D5CA10_Handle
{
    sub_0000000140D5CA10_Node* pNode;
};

// 0x0000000140D5CA10
bool sub_0000000140D5CA10(void* pContext, const sub_0000000140D5CA10_Handle* pHandle, int* pIndex)
{
    if (pHandle->pNode == nullptr)
    {
        return false;
    }
    if (pHandle->pNode->IsEmpty())
    {
        return false;
    }
    const sub_0000000140D5CA10_Index* pEntry = pHandle->pNode->pIndex;
    if (pEntry == nullptr || pEntry->nValue == -1)
    {
        return false;
    }
    *pIndex = pEntry->nValue;
    return true;
}
