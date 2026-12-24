struct Owner_1402BC040;
void sub_00000001402ABD90(unsigned char nVersion, Owner_1402BC040* pLevel, int nX, int nY, int nPreset, int nPicked, bool bFlag);   // 0x00000001402ABD90
// iblis: differs it takes seven arguments: this caller sets all of them

struct Row_1402B9DA0
{
    int nPreset;   // 0x00
    int nPicked;   // 0x04
    int nX;        // 0x08
    int nY;        // 0x0C
};
extern const Row_1402B9DA0 g_0000000141730F80[9];   // 0x0000000141730F80

// Places the level's nine fixed presets from the table, then one more in the middle.
// 0x00000001402B9DA0
void sub_00000001402B9DA0(unsigned char nVersion, Owner_1402BC040* pLevel)
{
    for (int i = 0; i < 9; ++i)
    {
        const Row_1402B9DA0& tRow = g_0000000141730F80[i];
        sub_00000001402ABD90(nVersion, pLevel, tRow.nX, tRow.nY, tRow.nPreset, tRow.nPicked, false);
    }
    sub_00000001402ABD90(nVersion, pLevel, 4, 4, 0x18A, -1, false);
}
