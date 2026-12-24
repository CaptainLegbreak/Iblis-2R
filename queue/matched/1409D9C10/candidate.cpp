struct Unk140A4C900Entry
{
    int nType;                              // 0x00
    int nSize;                              // 0x04
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409D9C10
void sub_00000001409D9C10(char* pThis)
{
    Unk140A4C900Entry* pEntry = ((Unk140A4C900Entry*)((Arena_1409C7D30*)(pThis + 0x20))->Allocate(8, 8));
    pEntry->nType = 0x33;
    pEntry->nSize = 8;
}
