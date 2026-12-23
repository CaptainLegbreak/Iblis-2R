struct Unk140A4C900Entry
{
    int nType;                              // 0x00
    int nSize;                              // 0x04
};

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// 0x0000000140A4C900
void sub_0000000140A4C900(char* pThis)
{
    Unk140A4C900Entry* pEntry = ((Unk140A4C900Entry*)((Arena_140A3AA20*)(pThis + 0x20))->Allocate(8, 8));
    pEntry->nType = 0x33;
    pEntry->nSize = 8;
}
