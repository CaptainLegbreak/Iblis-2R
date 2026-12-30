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
extern Binding g_00000001418FA580[0x8A];   // 0x00000001418FA580

bool sub_000000014012A190(const Binding* binding, const Input* input, U16 modifiers);   // 0x000000014012A190
bool sub_000000014012A330(const Binding* binding, const Input* input, U16 modifiers);   // 0x000000014012A330
// iblis: differs this unit declares it on its own view of the same types

static __forceinline int IsKeyDown(int nKey) { return (unsigned int)GetKeyState(nKey) >> 15 & 1; }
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

inline bool Dispatch_140130C70(const Input* pInput)
{
    const bool bShift = IsKeyDown(16);
    const bool bCtrl = IsKeyDown(17);
    const bool bAlt = IsKeyDown(18) ? true : false;
    U16 nModifiers = 0;
    nModifiers = bShift ? (nModifiers | ModifierMask(16)) : nModifiers;
    nModifiers = bCtrl ? (nModifiers | ModifierMask(17)) : nModifiers;
    nModifiers = bAlt ? (nModifiers | ModifierMask(18)) : nModifiers;

    if (nModifiers)
    {
        for (int i = 0; i < 0x8A; ++i)
        {
            if (sub_000000014012A190(&g_00000001418FA580[i], pInput, nModifiers))
                return sub_000000014012A330(&g_00000001418FA580[i], pInput, 0);
        }
    }
    for (int i = 0; i < 0x8A; ++i)
    {
        if (sub_000000014012A190(&g_00000001418FA580[i], pInput, 0))
            return sub_000000014012A330(&g_00000001418FA580[i], pInput, 0);
    }
    return false;
}

// 0x0000000140130C70
bool sub_0000000140130C70(const Input* pInput)
{
    if (pInput->bHandled)
        return false;
    if (pInput->key == 0x73 && IsKeyDown(18))
        return true;
    return Dispatch_140130C70(pInput);
}
