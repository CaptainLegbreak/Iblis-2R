struct Msg_140CB1A50
{
    int nType;   // 0x0
    unsigned char b4;   // 0x4
    unsigned char b5;   // 0x5
    unsigned char b6;   // 0x6
};

struct Owner_140CB1A50
{
    char pad0[0x178];
    unsigned char b178;   // 0x178
};

void sub_0000000140CB1860();   // 0x0000000140CB1860
extern int g_0000000141C814A4;   // 0x0000000141C814A4

// 0x0000000140CB1A50
void sub_0000000140CB1A50(Owner_140CB1A50* pOwner, Msg_140CB1A50* pMsg)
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
        int n = g_0000000141C814A4;
        if (n == 1)
            g_0000000141C814A4 = c ? n : 0;
        sub_0000000140CB1860();
    }
    pOwner->b178 = 0;
}
