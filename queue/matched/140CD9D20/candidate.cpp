struct sub_0000000140CD9D20_Entry
{
    unsigned char aUnknown00[8];
    volatile int nValue;
};

struct sub_0000000140CD9D20_Index
{
    unsigned char aUnknown00[0xB8];
    long long nValue;
};

struct sub_0000000140CD9D20_Node
{
    unsigned char aUnknown00[8];
    sub_0000000140CD9D20_Entry* pState;
    sub_0000000140CD9D20_Index* pIndex;

    bool IsEmpty() const
    {
        return pState != nullptr ? pState->nValue == 0 : true;
    }
};

struct sub_0000000140CD9D20_Handle
{
    sub_0000000140CD9D20_Node* pNode;
};

// 0x0000000140CD9D20
bool sub_0000000140CD9D20(void* pContext, const sub_0000000140CD9D20_Handle* pHandle, long long* pIndex)
{
    if (pHandle->pNode == nullptr)
    {
        return false;
    }
    if (pHandle->pNode->IsEmpty())
    {
        return false;
    }
    const sub_0000000140CD9D20_Index* pEntry = pHandle->pNode->pIndex;
    if (pEntry == nullptr)
    {
        return false;
    }
    *pIndex = pEntry->nValue;
    return true;
}
