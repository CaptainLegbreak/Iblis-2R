// Releases every key binding that the released key ends: each binding that matches the input with any modifier, and,
// when the released key is Shift, Ctrl or Alt, each binding that uses that modifier. Returns whether any release was
// handled.
typedef unsigned short U16;

#pragma pack(push, 1)
struct Binding
{
    unsigned action;                        // 0x00
    U16 key;                                // 0x04
    unsigned type;                          // 0x06
};
#pragma pack(pop)

struct Input
{
    char prefix[16];                        // 0x00
    unsigned key;                           // 0x10
    char gap14[4];                          // 0x14
    bool down, repeat;                      // 0x18
};

extern char g_00000001419E95F0[];   // 0x00000001419E95F0
// iblis: differs Typed packed10B binding array view of prior erased char[] storage; native action0/key4/mode6 and138 entries establish the layout.

bool sub_0000000140155210(const Binding* binding, const Input* input, U16 modifiers);   // 0x0000000140155210
bool sub_0000000140155510(const unsigned* key, void*, bool manual);   // 0x0000000140155510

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

// 0x000000014015BDF0
bool sub_000000014015BDF0(const Input* input)
{
    bool handled = false;
    bool modifier;
    switch ((U16)input->key)
    {
    case 16:
    case 17:
    case 18:
        modifier = true;
        break;
    default:
        modifier = false;
        break;
    }
    // non-original: signed table-address comparison reflects the observed code (positive user-space addresses)
    for (Binding* binding = (Binding*)g_00000001419E95F0;
         reinterpret_cast<long long>(binding) < reinterpret_cast<long long>(((Binding*)g_00000001419E95F0) + 138); ++binding)
    {
        if (sub_0000000140155210(binding, input, 0xf000)
            || (modifier && (U16)(binding->key & 0xf000) == ModifierMask((U16)input->key)))
            handled = sub_0000000140155510(&binding->action, nullptr, false) || handled;
    }
    return handled;
}
