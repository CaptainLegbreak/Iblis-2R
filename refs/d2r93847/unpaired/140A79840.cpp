// 0x0000000140A79840  sets the flag at +0x164, then runs four steps on the same object
// D2R-only (unidentified class).

struct D2Owner140A79840Strc
{
    char _unk0x000[0x164];
    bool bFlag164;                                     // +0x164
};

void sub_0000000140A742D0(D2Owner140A79840Strc* pOwner);   // 0x0000000140A742D0
void sub_0000000140A7DB80(D2Owner140A79840Strc* pOwner);   // 0x0000000140A7DB80
void sub_0000000140A7DD00(D2Owner140A79840Strc* pOwner);   // 0x0000000140A7DD00
void sub_0000000140A73EF0(D2Owner140A79840Strc* pOwner);   // 0x0000000140A73EF0

// 0x0000000140A79840
void sub_0000000140A79840(D2Owner140A79840Strc* pOwner)
{
    pOwner->bFlag164 = true;
    sub_0000000140A742D0(pOwner);
    sub_0000000140A7DB80(pOwner);
    sub_0000000140A7DD00(pOwner);
    sub_0000000140A73EF0(pOwner);
}
