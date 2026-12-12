struct sub_1402C15D0_Data
{
    char pad0[0x18];
    void* pUnk18;
    char pad20[0x28];
    int nUnk48;
    int nUnk4C;
};

int sub_000000014028DCD0(void* pContext, void* pUnk, unsigned char nFlag, int nUnk, int nUnk2);   // 0x000000014028DCD0

// 0x00000001402C15D0
int sub_00000001402C15D0(void* pContext, unsigned char nFlag, sub_1402C15D0_Data* pData)
{
    if (!pData)
    {
        return 0;
    }
    return sub_000000014028DCD0(pContext, pData->pUnk18, nFlag, pData->nUnk48, pData->nUnk4C);
}
