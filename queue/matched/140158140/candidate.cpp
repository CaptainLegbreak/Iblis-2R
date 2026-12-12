struct Unit {
    unsigned int reserved[3];
    unsigned int mode;
};
extern unsigned char g_0000000141D6826D; // 0x141D6826D
extern int g_PlayerIndex; // 0x141EBE5EC
Unit* sub_0000000140073B10(int); // 0x140073B10
void sub_0000000140159010(); // 0x140159010
void sub_000000014014FF40(int); // 0x14014FF40

// 0x140158140
void sub_0000000140158140()
{
    if (g_0000000141D6826D)
        return;
    Unit* player = sub_0000000140073B10(g_PlayerIndex);
    if (player && player->mode != 17) {
        sub_0000000140159010();
        sub_000000014014FF40(-1);
    }
}
