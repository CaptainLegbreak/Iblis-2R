void sub_0000000140ADB590(void* p);   // 0x0000000140ADB590

struct Unk140AEED90
{
    char unk0x00[0x40];
    void* p40;                              // 0x40
};

// 0x0000000140AEED90
Unk140AEED90* sub_0000000140AEED90(Unk140AEED90* pThis)
{
    sub_0000000140ADB590(pThis->p40);
    return pThis;
}
