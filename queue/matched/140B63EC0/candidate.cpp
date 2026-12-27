// The Debug build's source for this function (Iblis-2R-Debug 0x143802C40) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

struct Object_143802C40;
struct Object_143802C40
{
    char _unk0x00[0x10];
    void* p10;                          // 0x10
    char _unk0x18[0x10];
    unsigned int n28;                   // 0x28
    char _unk0x2C[0x16E4];
    unsigned short n1710;               // 0x1710
    char _unk0x1712[0x2];
    int n1714;                          // 0x1714
};

// 0x0000000140B63EC0
void sub_0000000140B63EC0(Object_143802C40* pArg1)
{
    if (pArg1->n1714 == 16)
    {
        ((unsigned char*)pArg1->p10)[pArg1->n28] = (unsigned char)(pArg1->n1710 & 255);
        ++pArg1->n28;
        ((unsigned char*)pArg1->p10)[pArg1->n28] = (unsigned char)(pArg1->n1710 >> 8);
        ++pArg1->n28;
        pArg1->n1710 = 0;
        pArg1->n1714 = 0;
        return;
    }
    if (pArg1->n1714 >= 8)
    {
        ((unsigned char*)pArg1->p10)[pArg1->n28] = *(unsigned char*)((char*)pArg1 + 5904);
        ++pArg1->n28;
        pArg1->n1710 >>= 8;
        pArg1->n1714 -= 8;
    }
}
