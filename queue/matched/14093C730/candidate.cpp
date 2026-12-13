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

struct Head_14093C730
{
    long long a;
    long long b;
};

struct Body_14093C730
{
    MemberA_14093C730 tA;                   // 0x00
    int n40;                                // 0x40
    char unk0x44[0x4];
    MemberB_14093C730 tB;                   // 0x48
    int n50;                                // 0x50
    int n54;                                // 0x54
    int n58;                                // 0x58
    int n5C;                                // 0x5C
    int n60;                                // 0x60
    int n64;                                // 0x64
    int n68;                                // 0x68

    void Assign(const Body_14093C730& tOther)
    {
        sub_000000014093CC40(&tA, &tOther.tA);
        n40 = tOther.n40;
        sub_000000014093E8D0(&tB, &tOther.tB);
        n50 = tOther.n50;
        n54 = tOther.n54;
        n58 = tOther.n58;
        n5C = tOther.n5C;
        n60 = tOther.n60;
        n64 = tOther.n64;
        n68 = tOther.n68;
    }
};

struct Obj_14093C730
{
    Head_14093C730 tHead;                   // 0x00
    Body_14093C730 tBody;                   // 0x10
};

// Copy: the 16-byte head, then the body (members at +0x10 and +0x58 through their copy functions, and the int fields).
// 0x000000014093C730
Obj_14093C730* sub_000000014093C730(Obj_14093C730* pThis, const Obj_14093C730* pOther)
{
    pThis->tHead = pOther->tHead;
    pThis->tBody.Assign(pOther->tBody);
    return pThis;
}
