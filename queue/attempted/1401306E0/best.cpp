// (As 0x140130620:) the display text for the modifier key bound to an action in a mode: looks the binding up in the active key
// table (modes 2 to 5 use the second table) and maps Shift, Ctrl or Alt to its string, or returns the empty string.
typedef unsigned short U16;

#pragma pack(push, 1)
struct Binding
{
    unsigned action;                        // 0x00
    U16 key;                                // 0x04
    unsigned mode;                          // 0x06
};
#pragma pack(pop)

extern Binding g_00000001418FA580[138];   // 0x00000001418FA580
// iblis: differs Typed packed10B binding array view of prior erased char[] storage; native action0/key4/mode6 and138 entries establish the layout.
extern Binding g_00000001418F87D0[138];   // 0x00000001418F87D0
extern const char g_0000000141568C30[];   // 0x0000000141568C30
extern void* g_00000001419018F8;   // 0x00000001419018F8
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70

// non-original: lookup helper that keeps the incoming default key on a miss; signed table-address comparisons reflect
// the observed code (positive user-space addresses).
inline void Find(U16& key, Binding* first, Binding* last, unsigned action, unsigned mode)
{
    for (Binding* p = first; reinterpret_cast<long long>(p) < reinterpret_cast<long long>(last); ++p)
    {
        if (p->action == action && p->mode == mode)
        {
            key = p->key;
            return;
        }
    }
}

inline void* ModifierText_1401306E0(unsigned action, unsigned mode)
{
    U16 key = 0xffff;
    if ((unsigned)(mode - 2) > 3)
        Find(key, g_00000001418FA580, g_00000001418FA580 + 138, action, mode);
    else
        Find(key, g_00000001418F87D0, g_00000001418F87D0 + 138, action, mode);
    switch (key & 0xf000)
    {
    case 0x1000:
        return sub_0000000140477C70(0xed2, g_00000001419018F8);
    case 0x2000:
        return sub_0000000140477C70(0xed3, g_00000001419018F8);
    case 0x4000:
        return sub_0000000140477C70(0xed4, g_00000001419018F8);
    }
    return (void*)g_0000000141568C30;
}

inline U16 BoundKey_1401306E0(unsigned action, unsigned mode)
{
    U16 key = 0xffff;
    if ((unsigned)(mode - 2) > 3)
        Find(key, g_00000001418FA580, g_00000001418FA580 + 138, action, mode);
    else
        Find(key, g_00000001418F87D0, g_00000001418F87D0 + 138, action, mode);
    return key;
}

// Returns the text for the key bound to an action in a mode: the 0x1000 and 0x2000 key kinds have their own strings
// (0xF2F, 0xF30), anything else gets its modifier text as 0x140130620 gives it.
// 0x00000001401306E0
void* sub_00000001401306E0(unsigned action, unsigned mode)
{
    switch (BoundKey_1401306E0(action, mode) & 0xf000)
    {
    case 0x1000:
        return sub_0000000140477C70(0xf2f, g_00000001419018F8);
    case 0x2000:
        return sub_0000000140477C70(0xf30, g_00000001419018F8);
    }
    return ModifierText_1401306E0(action, mode);
}
