struct D2Range140A15CC0Strc
{
    void* pData;                        // 0x00
    unsigned int nSize;                 // 0x08
};

void sub_0000000140A16F60(void* pObject, void* pData, unsigned int nBlockSize, void* pArg);   // 0x0000000140A16F60

// 0x0000000140A15CC0
void sub_0000000140A15CC0(char* pObject, D2Range140A15CC0Strc* pRange, void* pArg)
{
    sub_0000000140A16F60(pObject + 8, pRange->pData, pRange->nSize <= 0x10000 ? 0x10000 : 0x400000, pArg);
}
