struct Unk140A4C900Entry
{
    int nType;                              // 0x00
    int nSize;                              // 0x04
};

Unk140A4C900Entry* Allocate(char* pPool, int nSize, int nAlign);   // 0x0000000140A3AA20

// 0x0000000140A4C900
void sub_0000000140A4C900(char* pThis)
{
    Unk140A4C900Entry* pEntry = Allocate(pThis + 0x20, 8, 8);
    pEntry->nType = 0x33;
    pEntry->nSize = 8;
}
