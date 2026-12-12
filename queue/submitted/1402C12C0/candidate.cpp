struct sub_1402C12C0_Data
{
    char pad0[0x20];
    void* pUnk20;
    char pad28[0x10];
    void* pUnk38;
};

bool sub_0000000140300880(void* pFirst, void* pSecond, void* pUnk20, void* pUnk38, int nValue);   // 0x0000000140300880

// 0x00000001402C12C0
int sub_00000001402C12C0(void* pFirst, void* pSecond, int nValue, void* pUnused, sub_1402C12C0_Data* pData)
{
    if (!pData)
    {
        return 0;
    }
    return sub_0000000140300880(pFirst, pSecond, pData->pUnk20, pData->pUnk38, nValue);
}
