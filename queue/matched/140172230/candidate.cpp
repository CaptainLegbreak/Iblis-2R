#include <string.h>
// Swaps two elements of the owner's record vector by index.
struct SharedPtr_1400869B0;
struct String_1400357E0;
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pRight);   // 0x00000001400869B0
String_1400357E0* sub_0000000140172BD0(String_1400357E0* pThis, String_1400357E0* pOther);   // 0x0000000140172BD0

struct Head_1401729C0
{
    long long a[2];

    Head_1401729C0(Head_1401729C0& tOther)
    {
        a[0] = tOther.a[0];
        a[1] = tOther.a[1];
        memset(&tOther.a[0], 0, sizeof(tOther.a[0]));
        memset(&tOther.a[1], 0, sizeof(tOther.a[1]));
    }
    Head_1401729C0& operator=(Head_1401729C0& tRight)
    {
        sub_00000001400869B0(reinterpret_cast<SharedPtr_1400869B0*>(this), reinterpret_cast<SharedPtr_1400869B0*>(&tRight));
        return *this;
    }
};

struct Inner_1401729C0
{
    long long a[9];

    Inner_1401729C0(Inner_1401729C0& tOther)
    {
        sub_0000000140172BD0(reinterpret_cast<String_1400357E0*>(this), reinterpret_cast<String_1400357E0*>(&tOther));
    }
    Inner_1401729C0& operator=(Inner_1401729C0& tRight)
    {
        reinterpret_cast<String_14007A040*>(this)->MoveFrom(reinterpret_cast<String_14007A040&>(tRight));
        return *this;
    }
};

struct Pair_1401729C0
{
    float fX;
    float fY;
};

struct Record_1401729C0
{
    Head_1401729C0 tHead;         // 0x00
    int n10;                      // 0x10
    long long n18;                // 0x18
    int n20;                      // 0x20
    Inner_1401729C0 tFirst;       // 0x28
    Inner_1401729C0 tSecond;      // 0x70
    Inner_1401729C0 tThird;       // 0xB8
    float f100;                   // 0x100
    float f104;                   // 0x104
    char b108;                    // 0x108

    Record_1401729C0(Record_1401729C0& tOther)
        : tHead(tOther.tHead), n10(tOther.n10), n18(tOther.n18), n20(tOther.n20),
          tFirst(tOther.tFirst), tSecond(tOther.tSecond), tThird(tOther.tThird), f100(tOther.f100), f104(tOther.f104), b108(tOther.b108)
    {
    }
    ~Record_1401729C0();   // 0x0000000140172910
};

Record_1401729C0* sub_00000001401729C0(Record_1401729C0* pThis, Record_1401729C0* pRight);   // 0x00000001401729C0

inline void Swap_140172230(Record_1401729C0& tLeft, Record_1401729C0& tRight)
{
    Record_1401729C0 tTemp(tLeft);
    sub_00000001401729C0(&tLeft, &tRight);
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

struct Owner_1401720A0
{
    char aUnk00[0x38];
    Record_1401729C0* pFirst;     // 0x38
    Record_1401729C0* pLast;      // 0x40

    void sub_0000000140172230(unsigned long long nFirst, unsigned long long nSecond);
};

// 0x0000000140172230
void Owner_1401720A0::sub_0000000140172230(unsigned long long nFirst, unsigned long long nSecond)
{
    Swap_140172230(pFirst[nFirst], pFirst[nSecond]);
}
