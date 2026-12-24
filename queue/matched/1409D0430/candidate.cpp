struct Value_1409D0430
{
    void* pFirst;
    void* pSecond;
    void* pThird;
};

struct Context_1409D0430
{
    Value_1409D0430 Query(int nId, void* pArg1, void* pArg2, void* pArg3);   // 0x00000001409A5A20
};

struct Device_1409D0430
{
    char _pad00[0x28];
    Context_1409D0430* pContext;    // 0x28
};

struct Owner_1409D0430
{
    char _pad000[0x20];
    Device_1409D0430* pDevice;      // 0x20
    char _pad028[0x278 - 0x28];
    int nId;                        // 0x278

    Value_1409D0430 sub_00000001409D0430(void* pArg1, void* pArg2, void* pArg3);
};

// 0x00000001409D0430
Value_1409D0430 Owner_1409D0430::sub_00000001409D0430(void* pArg1, void* pArg2, void* pArg3)
{
    return pDevice->pContext->Query(nId, pArg1, pArg2, pArg3);
}
