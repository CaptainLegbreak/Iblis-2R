#pragma pack(push, 2)
struct sub_00000001400FF630Strc
{
    int n0;
    short n4;
};
#pragma pack(pop)

void sub_0000000140184D30(sub_00000001400FF630Strc* p);   // 0x0000000140184D30

// 0x00000001400FF630
void sub_00000001400FF630(const sub_00000001400FF630Strc* p)
{
    sub_00000001400FF630Strc tCopy = *p;
    sub_0000000140184D30(&tCopy);
}
