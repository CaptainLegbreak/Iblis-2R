struct Message_14118D320
{
    void* pVtable;
    void* pUnknownFields;
    unsigned int nHasBits;
    int nCachedSize;
    void* pSubMessage;
};

int sub_0000000140A6BCC0(void* pMessage);   // 0x0000000140A6BCC0
int sub_0000000140A6CFB0(void** ppUnknownFields);   // 0x0000000140A6CFB0

// 0x000000014118D320
int sub_000000014118D320(Message_14118D320* pMessage)
{
    int nSize = 0;
    unsigned int nBits = pMessage->nHasBits;
    if (nBits & 0xFF)
    {
        nSize = (nBits & 1) * 2;
        bool bHas = (nBits >> 1) & 1;
        if (bHas)
            nSize += sub_0000000140A6BCC0(pMessage->pSubMessage) + 1;
    }
    void* pFields = pMessage->pUnknownFields;
    if (pFields && reinterpret_cast<void**>(pFields)[1])
        nSize += sub_0000000140A6CFB0(&pMessage->pUnknownFields);
    pMessage->nCachedSize = nSize;
    return nSize;
}
