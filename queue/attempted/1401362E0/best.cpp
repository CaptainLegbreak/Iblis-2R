struct Set_1400BD770;
extern char g_0000000141E99E90[]; // 0x0000000141E99E90
bool sub_00000001400BD770(const Set_1400BD770* pSets, unsigned int nIndex, int nKey); // 0x00000001400BD770
void sub_0000000140135760(); // 0x0000000140135760
void sub_00000001415222E0(); // 0x00000001415222E0
extern "C" int atexit(void (*)());
struct Init_1401362E0
{
    Init_1401362E0()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct Vector2_1401362E0 { float x, y; };

struct Input_1401362E0
{
    Vector2_1401362E0 GetDirection(unsigned int nPlayer);
};

inline bool IsHeld(unsigned int nPlayer, int nKey)
{
    return sub_00000001400BD770(reinterpret_cast<const Set_1400BD770*>(g_0000000141E99E90), nPlayer, nKey);
}

// 0x00000001401362E0
Vector2_1401362E0 Input_1401362E0::GetDirection(unsigned int nPlayer)
{
    static Init_1401362E0 s_tInit;
    Vector2_1401362E0 tDirection = {};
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
