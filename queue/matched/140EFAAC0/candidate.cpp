struct Rect_140EFAAC0
{
    struct Quad { float f[4]; } tA, tB;
};

struct Owner_140EFAAC0
{
    char _pad000[0x1A0];
    Rect_140EFAAC0 tSource;         // 0x1A0
    char _pad1C0[0x220 - 0x1C0];
    Rect_140EFAAC0 tTarget;         // 0x220
    char _pad240[0x2A0 - 0x240];
    char tChild[8];                 // 0x2A0
};

void sub_0000000140782400(void* pChild);   // 0x0000000140782400

// 0x0000000140EFAAC0
bool sub_0000000140EFAAC0(Owner_140EFAAC0* pOwner)
{
    pOwner->tTarget.tA = pOwner->tSource.tA;
    pOwner->tTarget.tB = pOwner->tSource.tB;
    sub_0000000140782400(pOwner->tChild);
    return true;
}
