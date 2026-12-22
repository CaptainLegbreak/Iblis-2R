struct Set_1400D4F00;
extern char g_0000000141F892A0[]; // 0x0000000141F892A0
bool sub_00000001400D4F00(const Set_1400D4F00* pSets, unsigned int nIndex, int nKey); // 0x00000001400D4F00
void sub_00000001401619A0(); // 0x00000001401619A0
void sub_00000001415B0A60(); // 0x00000001415B0A60
extern "C" int atexit(void (*)());
struct Init_140162570
{
    Init_140162570()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct Vector2_140162570 { float x, y; };

struct Input_140162570
{
    Vector2_140162570 GetDirection(unsigned int nPlayer);
};

inline bool IsHeld(unsigned int nPlayer, int nKey)
{
    return sub_00000001400D4F00(reinterpret_cast<const Set_1400D4F00*>(g_0000000141F892A0), nPlayer, nKey);
}

// 0x0000000140162570
Vector2_140162570 Input_140162570::GetDirection(unsigned int nPlayer)
{
    static Init_140162570 s_tInit;
    Vector2_140162570 tDirection = {};
    if (IsHeld(nPlayer, 4))
        tDirection.x = -1.0f;
    else if (IsHeld(nPlayer, 8))
        tDirection.x = 1.0f;
    if (IsHeld(nPlayer, 1))
        tDirection.y = 1.0f;
    else if (IsHeld(nPlayer, 2))
        tDirection.y = -1.0f;
    return tDirection;
}
