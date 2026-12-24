struct Unk1409D3D80Flags
{
    unsigned char b0 : 1;
    unsigned char b1 : 1;
    unsigned char b2 : 1;
    unsigned char n3 : 5;
    unsigned char n8 : 2;
};

struct Unk140961170
{
    char unk0x00[0x10];
    Unk1409D3D80Flags tFlags;               // 0x10
    char unk0x12[0x118 - 0x12];
    unsigned char b118;                     // 0x118
};

// 0x0000000140961170
void sub_0000000140961170(Unk140961170* pThis)
{
    pThis->tFlags.b0 = 0;
    pThis->tFlags.b2 = pThis->b118 & 1;
    pThis->tFlags.n3 = 0;
    pThis->tFlags.n8 = 0;
}
