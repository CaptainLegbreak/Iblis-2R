struct sub_0000000140D6AC30_Buffer
{
    char _unk0x00[0x20];
    int* pBegin;                                     // +0x20
    char _unk0x28[0x8];
    int* pEnd;                                       // +0x30
};

sub_0000000140D6AC30_Buffer* sub_0000000140D66380(void* pObject);   // 0x0000000140D66380

// 0x0000000140D6AC30
long long sub_0000000140D6AC30(void* pObject)
{
    sub_0000000140D6AC30_Buffer* pBuffer = sub_0000000140D66380(pObject);
    if (pBuffer)
    {
        return pBuffer->pEnd - pBuffer->pBegin;
    }

    return 0;
}
