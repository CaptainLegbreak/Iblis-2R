struct Unk140A4C900Entry
{
    int nType;                              // 0x00
    int nSize;                              // 0x04
    void* pValue;                           // 0x08
};

Unk140A4C900Entry* sub_0000000140A3AA20(char* pPool, int nSize, int nAlign);   // 0x0000000140A3AA20

// 0x0000000140A4D480
void sub_0000000140A4D480(char* pThis, void* pValue)
{
    Unk140A4C900Entry* pEntry = sub_0000000140A3AA20(pThis + 0x20, 0x10, 8);
    pEntry->nType = 0xF;
    pEntry->nSize = 0x10;
    pEntry->pValue = pValue;
}
