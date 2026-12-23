typedef unsigned short U16;

#pragma pack(push, 1)
struct Binding
{
    unsigned action;                        // 0x00
    U16 key;                                // 0x04
    unsigned mode;                          // 0x06
};
#pragma pack(pop)

extern char g_00000001419E95F0[];   // 0x00000001419E95F0
// iblis: differs Typed packed10B binding array view of prior erased char[] storage; native action0/key4/mode6 and138 entries establish the layout.
extern Binding g_00000001419E7830[138];   // 0x00000001419E7830
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
const char* sub_000000014015B830(unsigned int nCommand, int nSlot, bool bFlags);   // 0x000000014015B830
// iblis: differs the flag is a bool here: this caller passes it on zero-extended again (movzx r8d, r11b)

// non-original: lookup helper that keeps the incoming default key on a miss; signed table-address comparisons reflect
// the observed code (positive user-space addresses).
__forceinline void Find(U16& key, Binding* first, Binding* last, unsigned action, unsigned mode)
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

__forceinline bool IsBound_14015BB00(unsigned action, unsigned mode)
{
    U16 key = 0xffff;
    if ((unsigned)(mode - 2) > 3)
        Find(key, (Binding*)g_00000001419E95F0, ((Binding*)g_00000001419E95F0) + 138, action, mode);
    else
        Find(key, g_00000001419E7830, g_00000001419E7830 + 138, action, mode);
    return key != 0xffff;
}

// The display text of the first mode that binds the action: modes 1 and 0, or 2 to 5 when the flag at 0x141EBE4B7 is set.
// 0x000000014015BB00
const char* sub_000000014015BB00(unsigned action, bool bFlags)
{
    const char* szText = nullptr;
    if (!g_0000000141EBE4B7)
    {
        if (IsBound_14015BB00(action, 1))
            szText = sub_000000014015B830(action, 1, bFlags);
        else if (IsBound_14015BB00(action, 0))
            szText = sub_000000014015B830(action, 0, bFlags);
    }
    else
    {
        if (IsBound_14015BB00(action, 2))
            szText = sub_000000014015B830(action, 2, bFlags);
        else if (IsBound_14015BB00(action, 3))
            szText = sub_000000014015B830(action, 3, bFlags);
        else if (IsBound_14015BB00(action, 4))
            szText = sub_000000014015B830(action, 4, bFlags);
        else if (IsBound_14015BB00(action, 5))
            szText = sub_000000014015B830(action, 5, bFlags);
    }
    return szText;
}
