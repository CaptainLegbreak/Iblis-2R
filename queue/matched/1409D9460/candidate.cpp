struct Unk140A4C900Entry
{
    int nType;                              // 0x00
    int nSize;                              // 0x04
    bool bValue;                            // 0x08
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409D9460
void sub_00000001409D9460(char* pThis, bool bValue)
{
    Unk140A4C900Entry* pEntry = ((Unk140A4C900Entry*)((Arena_1409C7D30*)(pThis + 0x40))->Allocate(0x10, 8));
    pEntry->nType = 0x2B;
    pEntry->nSize = 0x10;
    pEntry->bValue = bValue;
}
