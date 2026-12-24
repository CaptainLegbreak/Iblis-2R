struct D2Range140A15CC0Strc
{
    void* pData;                        // 0x00
    unsigned int nSize;                 // 0x08
};

void sub_00000001409A4350(void* pObject, void* pData, unsigned int nBlockSize, void* pArg);   // 0x00000001409A4350

// 0x00000001409A30B0
void sub_00000001409A30B0(char* pObject, D2Range140A15CC0Strc* pRange, void* pArg)
{
    sub_00000001409A4350(pObject + 8, pRange->pData, pRange->nSize <= 0x10000 ? 0x10000 : 0x400000, pArg);
}
