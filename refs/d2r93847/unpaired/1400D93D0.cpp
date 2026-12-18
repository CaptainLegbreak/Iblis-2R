// 0x00000001400D93D0  D2Client sound
// D2R-only: plays one of three sounds picked by a random roll from the generator 0x1400DB610 (roll % 3 into the
// table at 0x141CC43E0), through the sound-variant lookup 0x1400DA360 with mode 0.

struct D2RandomStrc;

extern const int g_0000000141CC43E0[3];   // 0x0000000141CC43E0

D2RandomStrc* sub_00000001400DB610();   // 0x00000001400DB610
unsigned int sub_00000001400D89D0(D2RandomStrc* pRandom);   // 0x00000001400D89D0
int sub_00000001400DA360(int nSoundId, int nMode);   // 0x00000001400DA360

// 0x00000001400D93D0
int sub_00000001400D93D0()
{
    const int nIndex = sub_00000001400D89D0(sub_00000001400DB610()) % 3;
    return sub_00000001400DA360(g_0000000141CC43E0[nIndex], 0);
}
