#pragma pack(push, 2)
struct sub_0000000140101300Strc
{
    int n0;
    short n4;
};
#pragma pack(pop)

void sub_0000000140180680(sub_0000000140101300Strc* p);   // 0x0000000140180680

// 0x0000000140101300
void sub_0000000140101300(const sub_0000000140101300Strc* p)
{
    sub_0000000140101300Strc tCopy = *p;
    sub_0000000140180680(&tCopy);
}
