// Creates the node through the general helper; when asked to and the result count is not positive, the node also
// takes the source's block (flags 0x08 and 0x20 set).
struct Source_0000000140ADFA50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void* GetBlock();
};
struct Context_0000000140ADFA50
{
    char unk0x00[0x48];
    Source_0000000140ADFA50* pSource;   // 0x48
};
struct Node_0000000140ADFA50
{
    char unk0x00[0x08];
    unsigned int nFlags;   // 0x08
    char unk0x0C[0x3C];
    void* pBlock;   // 0x48
};
Node_0000000140ADFA50* sub_0000000140ADEC70(void* pOwner, Context_0000000140ADFA50* pContext, int* pResult);   // 0x0000000140ADEC70

// 0x0000000140ADFA50
Node_0000000140ADFA50* sub_0000000140ADFA50(void* pOwner, Context_0000000140ADFA50* pContext, bool bTakeBlock, int* pResult)
{
    Node_0000000140ADFA50* pNode = sub_0000000140ADEC70(pOwner, pContext, pResult);
    if (bTakeBlock && *pResult <= 0)
    {
        void* pBlock = pContext->pSource->GetBlock();
        pNode->nFlags |= 0x28;
        pNode->pBlock = pBlock;
    }
    return pNode;
}
