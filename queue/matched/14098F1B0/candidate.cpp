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

struct Owner_1409809B0;
struct Target_140980580
{
    void sub_0000000140980580(Owner_1409809B0* pOwner);   // 0x0000000140980580
};

// 0x000000014098F1B0
void sub_000000014098F1B0(Unk14098F1B0* pThis, Unk14098F1B0Arg* pArg)
{
    if (pThis->p3F0)
        ((Target_140980580*)(pThis->a418))->sub_0000000140980580((Owner_1409809B0*)pArg->a348);
}
