struct sub_0000000140CD9EC0_Entry
{
    unsigned char aUnknown00[8];
    volatile int nValue;
};

struct sub_0000000140CD9EC0_Index
{
    unsigned char aUnknown00[0xC8];
    long long nValue;
};

struct sub_0000000140CD9EC0_Node
{
    unsigned char aUnknown00[8];
    sub_0000000140CD9EC0_Entry* pState;
    sub_0000000140CD9EC0_Index* pIndex;

    bool IsEmpty() const
    {
        return pState != nullptr ? pState->nValue == 0 : true;
    }
};

struct sub_0000000140CD9EC0_Handle
{
    sub_0000000140CD9EC0_Node* pNode;
};

// 0x0000000140CD9EC0
bool sub_0000000140CD9EC0(void* pContext, const sub_0000000140CD9EC0_Handle* pHandle, long long* pIndex)
{
    if (pHandle->pNode == nullptr)
    {
        return false;
    }
    if (pHandle->pNode->IsEmpty())
    {
        return false;
    }
    const sub_0000000140CD9EC0_Index* pEntry = pHandle->pNode->pIndex;
    if (pEntry == nullptr)
    {
        return false;
    }
    *pIndex = pEntry->nValue;
    return true;
}
