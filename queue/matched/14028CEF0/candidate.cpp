struct sub_14028CEF0_Data
{
    char pad0[0x20];
    void* pUnk20;
    char pad28[0x10];
    void* pUnk38;
};

bool sub_00000001402790E0(void* pFirst, void* pSecond, void* pUnk20, void* pUnk38, int nValue);   // 0x00000001402790E0

// 0x000000014028CEF0
int sub_000000014028CEF0(void* pFirst, void* pSecond, int nValue, void* pUnused, sub_14028CEF0_Data* pData)
{
    if (!pData)
    {
        return 0;
    }
    return sub_00000001402790E0(pFirst, pSecond, pData->pUnk20, pData->pUnk38, nValue);
}
