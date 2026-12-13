// Copy: the 16-byte head, then the body (the member at +0x10 through its copy function, the member at +0x50 through
// its copy function, two ints, the low flag bit at +0x60 and five more ints).
struct MemberA_14093C730
{
    char data[0x40];
};

struct MemberB_14093C730
{
    char data[0x8];
};

void sub_000000014093CC40(MemberA_14093C730* pDest, const MemberA_14093C730* pSrc);   // 0x000000014093CC40
void sub_000000014093E8D0(MemberB_14093C730* pDest, const MemberB_14093C730* pSrc);   // 0x000000014093E8D0

struct Head_14093C530
{
    long long a;
    long long b;
};

struct Body_14093C530
{
    MemberA_14093C730 tA;                   // 0x00
    MemberB_14093C730 tB;                   // 0x40
    int n48;                                // 0x48
    int n4C;                                // 0x4C
    unsigned char bFlag : 1;                // 0x50
    int n54;                                // 0x54
    int n58;                                // 0x58
    int n5C;                                // 0x5C
    int n60;                                // 0x60
    int n64;                                // 0x64

    void Assign(const Body_14093C530& tOther)
    {
        sub_000000014093CC40(&tA, &tOther.tA);
        sub_000000014093E8D0(&tB, &tOther.tB);
        n48 = tOther.n48;
        n4C = tOther.n4C;
        bFlag = tOther.bFlag;
        n54 = tOther.n54;
        n58 = tOther.n58;
        n5C = tOther.n5C;
        n60 = tOther.n60;
        n64 = tOther.n64;
    }
};

struct Obj_14093C530
{
    Head_14093C530 tHead;                   // 0x00
    Body_14093C530 tBody;                   // 0x10
};

// 0x000000014093C530
Obj_14093C530* sub_000000014093C530(Obj_14093C530* pThis, const Obj_14093C530* pOther)
{
    pThis->tHead = pOther->tHead;
    pThis->tBody.Assign(pOther->tBody);
    return pThis;
}
