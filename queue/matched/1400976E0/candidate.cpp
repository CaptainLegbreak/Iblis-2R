struct D2StateStrc
{
    char pad0x00[0xD8];
    bool bFlag;                             // 0xD8
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// True when the global state exists and its flag is clear.
// 0x00000001400976E0
bool sub_00000001400976E0()
{
    return ((D2StateStrc*)g_0000000141E076A8) && !((D2StateStrc*)g_0000000141E076A8)->bFlag;
}
