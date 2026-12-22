struct Owner_140304C30;
void sub_00000001402F3BA0(unsigned char nVersion, Owner_140304C30* pLevel, int nX, int nY, int nPreset, int nPicked, bool bFlag);   // 0x00000001402F3BA0
// iblis: differs it takes seven arguments: this caller sets all of them

struct Row_140302990
{
    int nPreset;   // 0x00
    int nPicked;   // 0x04
    int nX;        // 0x08
    int nY;        // 0x0C
};
extern const Row_140302990 g_0000000141730F80[9];   // 0x0000000141730F80

// Places the level's nine fixed presets from the table, then one more in the middle.
// 0x0000000140302990
void sub_0000000140302990(unsigned char nVersion, Owner_140304C30* pLevel)
{
    for (int i = 0; i < 9; ++i)
    {
        const Row_140302990& tRow = g_0000000141730F80[i];
        sub_00000001402F3BA0(nVersion, pLevel, tRow.nX, tRow.nY, tRow.nPreset, tRow.nPicked, false);
    }
    sub_00000001402F3BA0(nVersion, pLevel, 4, 4, 0x18A, -1, false);
}
