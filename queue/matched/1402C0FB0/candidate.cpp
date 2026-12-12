struct sub_00000001402C0FB0_Source
{
    char _00[0x30];
    void* p30;
    char _38[0x8];
    int n40;
};

int sub_00000001402DBF10(void* pContext, void* pZero, void* pData, int nThird, int nSecond, int nValue);   // 0x00000001402DBF10

// 0x00000001402C0FB0
int sub_00000001402C0FB0(void* pContext, int nSecond, int nThird, void* pUnused, sub_00000001402C0FB0_Source* pSource)
{
    if (!pSource)
    {
        return 0;
    }

    return sub_00000001402DBF10(pContext, nullptr, pSource->p30, nThird, nSecond, pSource->n40);
}
