void sub_0000000140A61800(void* p);   // 0x0000000140A61800

struct Unk140A75000
{
    char unk0x00[0x40];
    void* p40;                              // 0x40
};

// 0x0000000140A75000
Unk140A75000* sub_0000000140A75000(Unk140A75000* pThis)
{
    sub_0000000140A61800(pThis->p40);
    return pThis;
}
