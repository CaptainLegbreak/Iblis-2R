// 0x000000014087EFE0  flushes pending items, notifies the member at +0x570, then a D2RLoader-redirected call
// D2R-only: when the count at +0x560 is non-zero, 0x14087F020 handles the items; then the interface at +0x570
// gets its third virtual call, and the last call (redirected by D2RLoader, original unknown) finishes.

struct D2Interface14087EFE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
};

struct D2Owner14087EFE0Strc
{
    char _unk0x000[0x560];
    unsigned long long nItemCount;                     // +0x560
    char _unk0x568[0x08];
    D2Interface14087EFE0 tListener;                    // +0x570
};

void sub_000000014087F020(D2Owner14087EFE0Strc* pOwner);   // 0x000000014087F020
void sub_000000014087F00E_Unknown(D2Owner14087EFE0Strc* pOwner);

// 0x000000014087EFE0
void sub_000000014087EFE0(D2Owner14087EFE0Strc* pOwner)
{
    if (pOwner->nItemCount > 0)
    {
        sub_000000014087F020(pOwner);
    }
    pOwner->tListener.Slot2();
    sub_000000014087F00E_Unknown(pOwner);
}
