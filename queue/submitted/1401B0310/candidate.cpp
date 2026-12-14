// Copies one record into another: the leading member, the plain fields and the three inner blocks.
struct Member20_14057E040;
struct Inner_1405A26B0;
Member20_14057E040* sub_0000000140097000(Member20_14057E040* pThis, Member20_14057E040* pRight);   // 0x0000000140097000
void sub_0000000140088E90(Inner_1405A26B0* pDst, Inner_1405A26B0* pSrc);   // 0x0000000140088E90

struct Head_1401B0310
{
    long long a[2];
    Head_1401B0310& operator=(Head_1401B0310& tRight)
    {
        sub_0000000140097000(reinterpret_cast<Member20_14057E040*>(this), reinterpret_cast<Member20_14057E040*>(&tRight));
        return *this;
    }
};

struct Inner_1401B0310
{
    long long a[9];
    Inner_1401B0310& operator=(Inner_1401B0310& tRight)
    {
        sub_0000000140088E90(reinterpret_cast<Inner_1405A26B0*>(this), reinterpret_cast<Inner_1405A26B0*>(&tRight));
        return *this;
    }
};

struct Pair_1401B0310
{
    float fX;
    float fY;
};

struct Record_1401B0310
{
    Head_1401B0310 tHead;         // 0x00
    int n10;                      // 0x10
    long long n18;                // 0x18
    int n20;                      // 0x20
    Inner_1401B0310 tFirst;       // 0x28
    Inner_1401B0310 tSecond;      // 0x70
    Inner_1401B0310 tThird;       // 0xB8
    Pair_1401B0310 t100;          // 0x100
    char b108;                    // 0x108
};

// The record's compiler-generated copy assignment.
// 0x00000001401B0310
Record_1401B0310* sub_00000001401B0310(Record_1401B0310* pThis, Record_1401B0310* pRight)
{
    *pThis = *pRight;
    return pThis;
}
