#pragma pack(push, 2)
struct sub_00000001400E5160Strc
{
    int n0;
    short n4;
};
#pragma pack(pop)

void sub_000000014014DD50(sub_00000001400E5160Strc* p);   // 0x000000014014DD50

// 0x00000001400E5160
void sub_00000001400E5160(const sub_00000001400E5160Strc* p)
{
    sub_00000001400E5160Strc tCopy = *p;
    sub_000000014014DD50(&tCopy);
}
