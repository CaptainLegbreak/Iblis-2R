typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548
void sub_0000000140B85790(void* pChannel);   // 0x0000000140B85790

struct Node_141147B40
{
    void* pData;                            // 0x00
    Node_141147B40* pNext;                  // 0x08
};

struct Owner_141147B40
{
    char unk0x00[0x78];
    void* pChannel;                         // 0x78
    char unk0x80[0x28];
    Node_141147B40* pNodes;                 // 0xA8
};

// Closes the channel at +0x78, then frees every node of the list at +0xA8 and its data.
// 0x0000000141147B40
void sub_0000000141147B40(Owner_141147B40* pThis)
{
    if (pThis->pChannel)
    {
        void* pChannel = pThis->pChannel;
        sub_0000000140B85790(&pChannel);
        pThis->pChannel = nullptr;
    }
    Node_141147B40* pNode = pThis->pNodes;
    if (pNode)
    {
        do
        {
            Node_141147B40* pNext = pNode->pNext;
            gpfn_0000000141997548(pNode->pData);
            pNode->pData = nullptr;
            gpfn_0000000141997548(pNode);
            pNode = pNext;
        } while (pNode);
        pThis->pNodes = nullptr;
    }
}
