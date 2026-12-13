struct sub_0000000140726470_Child
{
    unsigned char pad0[8];
    void* pData;
};

struct sub_0000000140726470_Message
{
    unsigned char pad0[8];
    sub_0000000140726470_Child* pChild;
    unsigned int nFlags;
    int nCachedSize;
    void* pName;
};

int sub_0000000140A6BCC0(void* pName); // 0x0000000140A6BCC0
int sub_0000000140A6CFB0(sub_0000000140726470_Child** ppChild); // 0x0000000140A6CFB0

// 0x0000000140726470
int sub_0000000140726470(sub_0000000140726470_Message* pMessage)
{
    unsigned int nFlags = pMessage->nFlags;
    int nSize = 0;
    if ((unsigned char)nFlags)
    {
        if (nFlags & 1)
            nSize = sub_0000000140A6BCC0(pMessage->pName) + 1;
        if ((nFlags >> 1) & 1)
            nSize += 2;
    }
    if (pMessage->pChild && pMessage->pChild->pData)
        nSize += sub_0000000140A6CFB0(&pMessage->pChild);
    pMessage->nCachedSize = nSize;
    return nSize;
}
