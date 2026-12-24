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

struct Head_1408CAEC0
{
    long long a;
    long long b;
};

struct Body_1408CAEC0
{
    MemberA_1408CAEC0 tA;                   // 0x00
    int n40;                                // 0x40
    char unk0x44[0x4];
    MemberB_1408CAEC0 tB;                   // 0x48
    int n50;                                // 0x50
    int n54;                                // 0x54
    int n58;                                // 0x58
    int n5C;                                // 0x5C
    int n60;                                // 0x60
    int n64;                                // 0x64
    int n68;                                // 0x68

    void Assign(const Body_1408CAEC0& tOther)
    {
        sub_00000001408CB3D0(&tA, &tOther.tA);
        n40 = tOther.n40;
        sub_00000001408CD060(&tB, &tOther.tB);
        n50 = tOther.n50;
        n54 = tOther.n54;
        n58 = tOther.n58;
        n5C = tOther.n5C;
        n60 = tOther.n60;
        n64 = tOther.n64;
        n68 = tOther.n68;
    }
};

struct Obj_1408CAEC0
{
    Head_1408CAEC0 tHead;                   // 0x00
    Body_1408CAEC0 tBody;                   // 0x10
};

// Copy: the 16-byte head, then the body (members at +0x10 and +0x58 through their copy functions, and the int fields).
// 0x00000001408CAEC0
Obj_1408CAEC0* sub_00000001408CAEC0(Obj_1408CAEC0* pThis, const Obj_1408CAEC0* pOther)
{
    pThis->tHead = pOther->tHead;
    pThis->tBody.Assign(pOther->tBody);
    return pThis;
}
