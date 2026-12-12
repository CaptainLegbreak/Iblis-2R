struct Value_140A43120
{
    void* pFirst;
    void* pSecond;
    void* pThird;
};

struct Context_140A43120
{
    Value_140A43120 sub_0000000140A18630(int nId, void* pArg1, void* pArg2, void* pArg3);   // 0x0000000140A18630
};

struct Device_140A43120
{
    char _pad00[0x28];
    Context_140A43120* pContext;    // 0x28
};

struct Owner_140A43120
{
    char _pad000[0x20];
    Device_140A43120* pDevice;      // 0x20
    char _pad028[0x278 - 0x28];
    int nId;                        // 0x278

    Value_140A43120 sub_0000000140A43120(void* pArg1, void* pArg2, void* pArg3);
};

// 0x0000000140A43120
Value_140A43120 Owner_140A43120::sub_0000000140A43120(void* pArg1, void* pArg2, void* pArg3)
{
    return pDevice->pContext->sub_0000000140A18630(nId, pArg1, pArg2, pArg3);
}
