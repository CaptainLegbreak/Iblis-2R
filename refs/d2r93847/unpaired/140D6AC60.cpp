struct sub_0000000140D6AC60_Buffer
{
    char _unk0x00[0x20];
    int* pBegin;                                     // +0x20
    char _unk0x28[0x8];
    int* pEnd;                                       // +0x30
};

sub_0000000140D6AC60_Buffer* sub_0000000140D66430(void* pObject);   // 0x0000000140D66430

// 0x0000000140D6AC60
long long sub_0000000140D6AC60(void* pObject)
{
    sub_0000000140D6AC60_Buffer* pBuffer = sub_0000000140D66430(pObject);
    if (pBuffer)
    {
        return pBuffer->pEnd - pBuffer->pBegin;
    }

    return 0;
}
