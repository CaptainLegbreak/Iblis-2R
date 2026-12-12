struct sub_00000001407CD3A0_Buffer
{
    char pad[0x10];
    unsigned __int64 nLength;
    char* pData;
};

// 0x00000001407CD3A0
unsigned __int64 sub_00000001407CD3A0(sub_00000001407CD3A0_Buffer* pBuffer)
{
    if (pBuffer->pData)
        return pBuffer->nLength + 1;
    return pBuffer->nLength;
}
