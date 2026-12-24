#pragma pack(push, 2)
struct sub_00000001400E3420Strc
{
    int n0;
    short n4;
};
#pragma pack(pop)

void sub_0000000140150390(sub_00000001400E3420Strc* p);   // 0x0000000140150390

// 0x00000001400E3420
void sub_00000001400E3420(const sub_00000001400E3420Strc* p)
{
    sub_00000001400E3420Strc tCopy = *p;
    sub_0000000140150390(&tCopy);
}
