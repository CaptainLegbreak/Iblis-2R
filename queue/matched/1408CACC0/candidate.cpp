// Copy: the 16-byte head, then the body (the member at +0x10 through its copy function, the member at +0x50 through
// its copy function, two ints, the low flag bit at +0x60 and five more ints).
struct MemberA_1408CAEC0
{
    char data[0x40];
};

struct MemberB_1408CAEC0
{
    char data[0x8];
};

void sub_00000001408CB3D0(MemberA_1408CAEC0* pDest, const MemberA_1408CAEC0* pSrc);   // 0x00000001408CB3D0
void sub_00000001408CD060(MemberB_1408CAEC0* pDest, const MemberB_1408CAEC0* pSrc);   // 0x00000001408CD060

struct Head_1408CACC0
{
    long long a;
    long long b;
};

struct Body_1408CACC0
{
    MemberA_1408CAEC0 tA;                   // 0x00
    MemberB_1408CAEC0 tB;                   // 0x40
    int n48;                                // 0x48
    int n4C;                                // 0x4C
    unsigned char bFlag : 1;                // 0x50
    int n54;                                // 0x54
    int n58;                                // 0x58
    int n5C;                                // 0x5C
    int n60;                                // 0x60
    int n64;                                // 0x64

    void Assign(const Body_1408CACC0& tOther)
    {
        sub_00000001408CB3D0(&tA, &tOther.tA);
        sub_00000001408CD060(&tB, &tOther.tB);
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

struct Obj_1408CACC0
{
    Head_1408CACC0 tHead;                   // 0x00
    Body_1408CACC0 tBody;                   // 0x10
};

// 0x00000001408CACC0
Obj_1408CACC0* sub_00000001408CACC0(Obj_1408CACC0* pThis, const Obj_1408CACC0* pOther)
{
    pThis->tHead = pOther->tHead;
    pThis->tBody.Assign(pOther->tBody);
    return pThis;
}
