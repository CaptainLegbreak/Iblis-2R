struct sub_000000014028CBE0_Source
{
    char _00[0x30];
    void* p30;
    char _38[0x8];
    int n40;
};

int sub_0000000140294180(void* pContext, void* pZero, void* pData, int nThird, int nSecond, int nValue);   // 0x0000000140294180

// 0x000000014028CBE0
int sub_000000014028CBE0(void* pContext, int nSecond, int nThird, void* pUnused, sub_000000014028CBE0_Source* pSource)
{
    if (!pSource)
    {
        return 0;
    }

    return sub_0000000140294180(pContext, nullptr, pSource->p30, nThird, nSecond, pSource->n40);
}
