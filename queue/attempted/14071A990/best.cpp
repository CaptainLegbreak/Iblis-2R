struct Message_14071A990
{
    char pad_0000[0x8];   // 0x00
    void* pRepeated;      // 0x08
    unsigned int nHasBits;  // 0x10
    int nCachedSize;      // 0x14
    void* pName;          // 0x18
};

int sub_0000000140A6BCC0(void* pName);   // 0x0000000140A6BCC0
int sub_0000000140A6CFB0(void** ppRepeated);   // 0x0000000140A6CFB0

// 0x000000014071A990
int sub_000000014071A990(Message_14071A990* pMessage)
{
    int nSize = 0;
    if (pMessage->nHasBits & 1)
        nSize = sub_0000000140A6BCC0(pMessage->pName) + 1;
    void** ppRepeated = &pMessage->pRepeated;
    if (*ppRepeated && ((void**)*ppRepeated)[1])
        nSize += sub_0000000140A6CFB0(ppRepeated);
    pMessage->nCachedSize = nSize;
    return nSize;
}
