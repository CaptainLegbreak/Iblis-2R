// 0x000000014061B900  lane 2r-djd1
// Updates two embedded parts, resets a pending state when it is in state 1 and both blockers are clear, then runs the
// owner's common update.
struct Part_14061B900
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Update();   // slot 0x10
};

struct Owner_14061B900;
void sub_0000000140612FC0(Owner_14061B900* pOwner);   // 0x0000000140612FC0

struct Owner_14061B900
{
    char pad0000[0x12D0];
    int n12D0;                    // +0x12D0
    char pad12D4[0x12EC - 0x12D4];
    int n12EC;                    // +0x12EC
    bool b12F0;                   // +0x12F0
    unsigned char nState;         // +0x12F1
    char pad12F2[0x1300 - 0x12F2];
    Part_14061B900 tFirst;        // +0x1300
    char pad1308[0x1879 - 0x1308];
    bool b1879;                   // +0x1879
    char pad187A[0x1D90 - 0x187A];
    Part_14061B900 tSecond;       // +0x1D90
    char pad1D98[0x2309 - 0x1D98];
    bool b2309;                   // +0x2309
};

// 0x000000014061B900
void sub_000000014061B900(Owner_14061B900* pOwner)
{
    pOwner->tFirst.Update();
    pOwner->tSecond.Update();
    if (pOwner->nState == 1 && !pOwner->b2309 && !pOwner->b1879)
    {
        pOwner->b12F0 = false;
        pOwner->nState = 0;
        pOwner->n12D0 = 1;
        pOwner->n12EC = 0;
    }
    sub_0000000140612FC0(pOwner);
}
