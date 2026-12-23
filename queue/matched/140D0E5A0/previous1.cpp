void* sub_00000001400A4060();   // 0x00000001400A4060
int sub_0000000140823E40(void* p); // 0x0000000140823E40
void sub_0000000140CFEF60(void* pThis);   // 0x0000000140CFEF60

struct Unk140D0E5A0
{
    char unk0x00[0x1E8];
    int n1E8;                               // 0x1E8
};

// 0x0000000140D0E5A0
void sub_0000000140D0E5A0(Unk140D0E5A0* pThis)
{
    pThis->n1E8 = sub_0000000140823E40(sub_00000001400A4060());
    sub_0000000140CFEF60(pThis);
}
