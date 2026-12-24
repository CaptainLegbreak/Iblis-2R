struct sub_000000014002F440_Element
{
    char pad0x00[0x0C];
    unsigned int nState;                    // 0x0C
};

extern unsigned char g_0000000141C79061; // 0x141C79061
extern int g_0000000141DD231C;    // 0x0000000141DD231C
extern int g_0000000141DD238C;    // 0x0000000141DD238C
extern sub_000000014002F440_Element g_0000000141D22FE0[8];   // 0x0000000141D22FE0

void sub_0000000140091360();   // 0x0000000140091360
void sub_0000000140120330();   // 0x0000000140120330

// 0x000000014006F050
bool sub_000000014006F050()
{
    g_0000000141DD231C = 0;
    if (g_0000000141C79061)
    {
        sub_0000000140091360();
        for (int i = 0; i < 8; ++i)
            g_0000000141D22FE0[i].nState = 0x130013;
        return false;
    }
    sub_0000000140120330();
    g_0000000141DD238C = 1;
    return false;
}
