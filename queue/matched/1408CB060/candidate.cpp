// Copy: the 16-byte head, then the body (the member at +0x10 through its copy function, the shared pointer at +0x50
// through its assign, the four ints, and the low flag bit at +0x68).
struct MemberA_1408CAEC0
{
    char data[0x40];
};

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};

void sub_00000001408CB3D0(MemberA_1408CAEC0* pDest, const MemberA_1408CAEC0* pSrc);   // 0x00000001408CB3D0
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

struct Head_1408CB060
{
    long long a;
    long long b;
};

struct Body_1408CB060
{
    MemberA_1408CAEC0 tA;                   // 0x00
    SharedRef_00000001405A5060 tShared;     // 0x40
    int n48;                                // 0x48
    int n4C;                                // 0x4C
    int n50;                                // 0x50
    int n54;                                // 0x54
    unsigned char bFlag : 1;                // 0x58

    void Assign(const Body_1408CB060& tOther)
    {
        sub_00000001408CB3D0(&tA, &tOther.tA);
        sub_00000001405AD780(&tShared, tOther.tShared.pShared);
        n48 = tOther.n48;
        n4C = tOther.n4C;
        n50 = tOther.n50;
        n54 = tOther.n54;
        bFlag = tOther.bFlag;
    }
};

struct Obj_1408CB060
{
    Head_1408CB060 tHead;                   // 0x00
    Body_1408CB060 tBody;                   // 0x10
};

// 0x00000001408CB060
Obj_1408CB060* sub_00000001408CB060(Obj_1408CB060* pThis, const Obj_1408CB060* pOther)
{
    pThis->tHead = pOther->tHead;
    pThis->tBody.Assign(pOther->tBody);
    return pThis;
}
