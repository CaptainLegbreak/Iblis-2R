// Runs the key binding that a key event triggers: Alt+F4 is left to the system, then the bindings that need the
// modifiers held now are tried, then those with none. Returns what the binding's handler returns.
using U16 = unsigned short;
#pragma pack(push, 1)
struct Binding
{
    unsigned action;
    U16 key;
    unsigned type;
};
#pragma pack(pop)
struct Input
{
    char prefix[16];
    unsigned key;                           // 0x10
    char gap14;
    bool bHandled;                          // 0x15
};
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int);
extern Binding g_00000001419E95F0[0x8A];   // 0x00000001419E95F0

bool sub_0000000140155210(const Binding* binding, const Input* input, U16 modifiers);   // 0x0000000140155210
bool sub_00000001401553B0(const Binding* binding, const Input* input, U16 modifiers);   // 0x00000001401553B0

inline U16 ModifierMask(U16 vk)
{
    switch (vk)
    {
    case 16: return 0x1000;
    case 17: return 0x2000;
    case 18: return 0x4000;
    default: return 0;
    }
}

inline bool Dispatch_14015BC90(const Input* pInput)
{
    const bool bShift = (unsigned)GetKeyState(16) >> 15;
    const bool bCtrl = (U16)GetKeyState(17) >> 15;
    const bool bAlt = (U16)GetKeyState(18) >> 15;
    U16 nModifiers = (U16)(bShift * ModifierMask(16));
    if (bCtrl)
        nModifiers |= ModifierMask(17);
    if (bAlt)
        nModifiers |= ModifierMask(18);

    if (nModifiers)
    {
        for (int i = 0; i < 0x8A; ++i)
        {
            if (sub_0000000140155210(&g_00000001419E95F0[i], pInput, nModifiers))
                return sub_00000001401553B0(&g_00000001419E95F0[i], pInput, 0);
        }
    }
    for (int i = 0; i < 0x8A; ++i)
    {
        if (sub_0000000140155210(&g_00000001419E95F0[i], pInput, 0))
            return sub_00000001401553B0(&g_00000001419E95F0[i], pInput, 0);
    }
    return false;
}

// 0x000000014015BC90
bool sub_000000014015BC90(const Input* pInput)
{
    if (pInput->bHandled)
        return false;
    if (pInput->key == 0x73 && (GetKeyState(18) & 0x8000))
        return true;
    return Dispatch_14015BC90(pInput);
}
