struct Unk140A4C900Entry
{
    int nType;                              // 0x00
    int nSize;                              // 0x04
    bool bValue;                            // 0x08
};

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// 0x0000000140A4C150
void sub_0000000140A4C150(char* pThis, bool bValue)
{
    Unk140A4C900Entry* pEntry = ((Unk140A4C900Entry*)((Arena_140A3AA20*)(pThis + 0x40))->Allocate(0x10, 8));
    pEntry->nType = 0x2B;
    pEntry->nSize = 0x10;
    pEntry->bValue = bValue;
}
