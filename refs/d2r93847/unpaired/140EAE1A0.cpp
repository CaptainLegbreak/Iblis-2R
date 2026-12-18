struct sub_0000000140EAE1A0_Self
{
    char _unk0x00[0x614];
    int nValue;                                      // +0x614
};

void sub_000000014170C380(void* pFirst, void* pSecond, int* pValue);   // 0x000000014170C380

// 0x0000000140EAE1A0
void sub_0000000140EAE1A0(sub_0000000140EAE1A0_Self* pSelf, void* pUnused, char* pFirst, char* pSecond)
{
    int nValue = pSelf->nValue;
    sub_000000014170C380(pFirst + 0x10, pSecond + 0x10, &nValue);
}
