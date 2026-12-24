#include <string.h>
// Swaps two elements of the owner's record vector by index.
struct Member20_14057E040;
struct Inner_1405A26B0;
struct Member_1401B03A0;
Member20_14057E040* sub_0000000140097000(Member20_14057E040* pThis, Member20_14057E040* pRight);   // 0x0000000140097000
void sub_0000000140088E90(Inner_1405A26B0* pDst, Inner_1405A26B0* pSrc);   // 0x0000000140088E90
void sub_00000001401B0520(Member_1401B03A0* pThis, Member_1401B03A0* pOther);   // 0x00000001401B0520

struct Head_1401B0310
{
    long long a[2];

    Head_1401B0310(Head_1401B0310& tOther)
    {
        a[0] = tOther.a[0];
        a[1] = tOther.a[1];
        memset(&tOther.a[0], 0, sizeof(tOther.a[0]));
        memset(&tOther.a[1], 0, sizeof(tOther.a[1]));
    }
    Head_1401B0310& operator=(Head_1401B0310& tRight)
    {
        sub_0000000140097000(reinterpret_cast<Member20_14057E040*>(this), reinterpret_cast<Member20_14057E040*>(&tRight));
        return *this;
    }
};

struct Inner_1401B0310
{
    long long a[9];

    Inner_1401B0310(Inner_1401B0310& tOther)
    {
        sub_00000001401B0520(reinterpret_cast<Member_1401B03A0*>(this), reinterpret_cast<Member_1401B03A0*>(&tOther));
    }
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
    float f100;                   // 0x100
    float f104;                   // 0x104
    char b108;                    // 0x108

    Record_1401B0310(Record_1401B0310& tOther)
        : tHead(tOther.tHead), n10(tOther.n10), n18(tOther.n18), n20(tOther.n20),
          tFirst(tOther.tFirst), tSecond(tOther.tSecond), tThird(tOther.tThird), f100(tOther.f100), f104(tOther.f104), b108(tOther.b108)
    {
    }
    ~Record_1401B0310();   // 0x00000001401B0260
};

Record_1401B0310* sub_00000001401B0310(Record_1401B0310* pThis, Record_1401B0310* pRight);   // 0x00000001401B0310

inline void Swap_1401AFB80(Record_1401B0310& tLeft, Record_1401B0310& tRight)
{
    Record_1401B0310 tTemp(tLeft);
    sub_00000001401B0310(&tLeft, &tRight);
    tRight.tHead = tTemp.tHead;
    tRight.n10 = tTemp.n10;
    tRight.n18 = tTemp.n18;
    tRight.n20 = tTemp.n20;
    tRight.tFirst = tTemp.tFirst;
    tRight.tSecond = tTemp.tSecond;
    tRight.tThird = tTemp.tThird;
    tRight.f100 = tTemp.f100;
    tRight.f104 = tTemp.f104;
    tRight.b108 = tTemp.b108;
}

struct Owner_1401AF9F0
{
    char aUnk00[0x38];
    Record_1401B0310* pFirst;     // 0x38
    Record_1401B0310* pLast;      // 0x40

    void sub_00000001401AFB80(unsigned long long nFirst, unsigned long long nSecond);
};

// 0x00000001401AFB80
void Owner_1401AF9F0::sub_00000001401AFB80(unsigned long long nFirst, unsigned long long nSecond)
{
    Swap_1401AFB80(pFirst[nFirst], pFirst[nSecond]);
}
