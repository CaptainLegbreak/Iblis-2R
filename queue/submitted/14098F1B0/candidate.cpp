struct Unk14098F1B0Arg
{
    char unk0x00[0x348];
    char a348[1];                           // 0x348
};

struct Unk14098F1B0
{
    char unk0x00[0x3F0];
    void* p3F0;                             // 0x3F0
    char unk0x3F8[0x418 - 0x3F8];
    char a418[1];                           // 0x418
};

void sub_0000000140980580(void* pTarget, void* pSource);   // 0x0000000140980580

// 0x000000014098F1B0
void sub_000000014098F1B0(Unk14098F1B0* pThis, Unk14098F1B0Arg* pArg)
{
    if (pThis->p3F0)
        sub_0000000140980580(pThis->a418, pArg->a348);
}
