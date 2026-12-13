struct Msg_140D34990
{
    int nType;   // 0x0
    unsigned char b4;   // 0x4
    unsigned char b5;   // 0x5
    unsigned char b6;   // 0x6
};

struct Owner_140D34990
{
    char pad0[0x178];
    unsigned char b178;   // 0x178
};

void sub_0000000140D347A0();   // 0x0000000140D347A0
extern int g_0000000141D706B0;   // 0x0000000141D706B0

// 0x0000000140D34990
void sub_0000000140D34990(Owner_140D34990* pOwner, Msg_140D34990* pMsg)
{
    if (pMsg->b6)
    {
        pOwner->b178 = 0;
        return;
    }
    if (pMsg->nType != 1)
        return;
    unsigned char c = pMsg->b4;
    if (c || pMsg->b5)
    {
        int n = g_0000000141D706B0;
        if (n == 1)
            g_0000000141D706B0 = c ? n : 0;
        sub_0000000140D347A0();
    }
    pOwner->b178 = 0;
}
