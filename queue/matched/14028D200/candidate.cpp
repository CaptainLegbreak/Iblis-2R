struct sub_14028D200_Data
{
    char pad0[0x18];
    void* pUnk18;
    char pad20[0x28];
    int nUnk48;
    int nUnk4C;
};

int sub_0000000140246CA0(void* pContext, void* pUnk, unsigned char nFlag, int nUnk, int nUnk2);   // 0x0000000140246CA0

// 0x000000014028D200
int sub_000000014028D200(void* pContext, unsigned char nFlag, sub_14028D200_Data* pData)
{
    if (!pData)
    {
        return 0;
    }
    return sub_0000000140246CA0(pContext, pData->pUnk18, nFlag, pData->nUnk48, pData->nUnk4C);
}
