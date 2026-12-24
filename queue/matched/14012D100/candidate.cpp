struct Unit {
    unsigned int reserved[3];
    unsigned int mode;
};
extern unsigned char g_0000000141C79061; // 0x141C79061
extern int g_PlayerIndex; // 0x141DD2314
Unit* sub_000000014006B290(int); // 0x14006B290
void sub_000000014012DFF0(); // 0x14012DFF0
void sub_0000000140124C20(int); // 0x140124C20

// 0x14012D100
void sub_000000014012D100()
{
    if (g_0000000141C79061)
        return;
    Unit* player = sub_000000014006B290(g_PlayerIndex);
    if (player && player->mode != 17) {
        sub_000000014012DFF0();
        sub_0000000140124C20(-1);
    }
}
