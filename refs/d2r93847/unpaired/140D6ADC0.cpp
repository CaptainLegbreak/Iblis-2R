struct sub_0000000140D6ADC0_Buffer
{
    char _unk0x00[0x20];
    int* pBegin;                                     // +0x20
    char _unk0x28[0x8];
    int* pEnd;                                       // +0x30
};

sub_0000000140D6ADC0_Buffer* sub_0000000140D682D0(void* pObject);   // 0x0000000140D682D0

// 0x0000000140D6ADC0
long long sub_0000000140D6ADC0(void* pObject)
{
    sub_0000000140D6ADC0_Buffer* pBuffer = sub_0000000140D682D0(pObject);
    if (pBuffer)
    {
        return pBuffer->pEnd - pBuffer->pBegin;
    }

    return 0;
}
