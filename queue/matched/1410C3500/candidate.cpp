typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8
void sub_0000000140B0B820(void* pChannel);   // 0x0000000140B0B820

struct Node_1410C3500
{
    void* pData;                            // 0x00
    Node_1410C3500* pNext;                  // 0x08
};

struct Owner_1410C3500
{
    char unk0x00[0x78];
    void* pChannel;                         // 0x78
    char unk0x80[0x28];
    Node_1410C3500* pNodes;                 // 0xA8
};

// Closes the channel at +0x78, then frees every node of the list at +0xA8 and its data.
// 0x00000001410C3500
void sub_00000001410C3500(Owner_1410C3500* pThis)
{
    if (pThis->pChannel)
    {
        void* pChannel = pThis->pChannel;
        sub_0000000140B0B820(&pChannel);
        pThis->pChannel = nullptr;
    }
    Node_1410C3500* pNode = pThis->pNodes;
    if (pNode)
    {
        do
        {
            Node_1410C3500* pNext = pNode->pNext;
            gpfn_00000001418A86E8(pNode->pData);
            pNode->pData = nullptr;
            gpfn_00000001418A86E8(pNode);
            pNode = pNext;
        } while (pNode);
        pThis->pNodes = nullptr;
    }
}
