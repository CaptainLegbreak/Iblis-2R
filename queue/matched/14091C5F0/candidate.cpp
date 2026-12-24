struct Unk14098F1B0Arg
{
    char unk0x00[0x348];
    char a348[1];                           // 0x348
};

struct Unk14091C5F0
{
    char unk0x00[0x3F0];
    void* p3F0;                             // 0x3F0
    char unk0x3F8[0x418 - 0x3F8];
    char a418[1];                           // 0x418
};

struct Owner_14090DE10;
struct Target_14090D9E0
{
    void sub_000000014090D9E0(Owner_14090DE10* pOwner);   // 0x000000014090D9E0
};

// 0x000000014091C5F0
void sub_000000014091C5F0(Unk14091C5F0* pThis, Unk14098F1B0Arg* pArg)
{
    if (pThis->p3F0)
        ((Target_14090D9E0*)(pThis->a418))->sub_000000014090D9E0((Owner_14090DE10*)pArg->a348);
}
