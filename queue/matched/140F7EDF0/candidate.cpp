struct Rect_140F7EDF0
{
    struct Quad { float f[4]; } tA, tB;
};

struct Owner_140F7EDF0
{
    char _pad000[0x1A0];
    Rect_140F7EDF0 tSource;         // 0x1A0
    char _pad1C0[0x220 - 0x1C0];
    Rect_140F7EDF0 tTarget;         // 0x220
    char _pad240[0x2A0 - 0x240];
    char tChild[8];                 // 0x2A0
};

void sub_00000001407F3520(void* pChild);   // 0x00000001407F3520

// 0x0000000140F7EDF0
bool sub_0000000140F7EDF0(Owner_140F7EDF0* pOwner)
{
    pOwner->tTarget.tA = pOwner->tSource.tA;
    pOwner->tTarget.tB = pOwner->tSource.tB;
    sub_00000001407F3520(pOwner->tChild);
    return true;
}
