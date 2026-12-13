// Copy: the 16-byte head, then the body (the member at +0x10 through its copy function, the shared pointer at +0x50
// through its assign, the four ints, and the low flag bit at +0x68).
struct MemberA_14093C730
{
    char data[0x40];
};

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};

void sub_000000014093CC40(MemberA_14093C730* pDest, const MemberA_14093C730* pSrc);   // 0x000000014093CC40
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

struct Head_14093C8D0
{
    long long a;
    long long b;
};

struct Body_14093C8D0
{
    MemberA_14093C730 tA;                   // 0x00
    SharedRef_0000000140614050 tShared;     // 0x40
    int n48;                                // 0x48
    int n4C;                                // 0x4C
    int n50;                                // 0x50
    int n54;                                // 0x54
    unsigned char bFlag : 1;                // 0x58

    void Assign(const Body_14093C8D0& tOther)
    {
        sub_000000014093CC40(&tA, &tOther.tA);
        sub_000000014061D0E0(&tShared, tOther.tShared.pShared);
        n48 = tOther.n48;
        n4C = tOther.n4C;
        n50 = tOther.n50;
        n54 = tOther.n54;
        bFlag = tOther.bFlag;
    }
};

struct Obj_14093C8D0
{
    Head_14093C8D0 tHead;                   // 0x00
    Body_14093C8D0 tBody;                   // 0x10
};

// 0x000000014093C8D0
Obj_14093C8D0* sub_000000014093C8D0(Obj_14093C8D0* pThis, const Obj_14093C8D0* pOther)
{
    pThis->tHead = pOther->tHead;
    pThis->tBody.Assign(pOther->tBody);
    return pThis;
}
