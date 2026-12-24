struct sub_000000014075C460_Buffer
{
    char pad[0x10];
    unsigned __int64 nLength;
    char* pData;
};

// 0x000000014075C460
unsigned __int64 sub_000000014075C460(sub_000000014075C460_Buffer* pBuffer)
{
    if (pBuffer->pData)
        return pBuffer->nLength + 1;
    return pBuffer->nLength;
}
