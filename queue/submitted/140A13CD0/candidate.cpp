struct Unk140A13CD0
{
    char unk0x00[0x88];
    bool b88;                               // 0x88
    char unk0x89[0x8C - 0x89];
    int n8C;                                // 0x8C
    char unk0x90[0x198 - 0x90];
    __int64 n198;                           // 0x198
};

// 0x0000000140A13CD0
int sub_0000000140A13CD0(Unk140A13CD0* pThis)
{
    pThis->n198 = -1;
    pThis->b88 = false;
    pThis->n8C = -1;
    return 0;
}
