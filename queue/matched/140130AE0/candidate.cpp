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
extern Binding g_00000001418F87D0[138];   // 0x00000001418F87D0
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
const char* sub_0000000140130810(unsigned int nCommand, int nSlot, bool bFlags);   // 0x0000000140130810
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

__forceinline bool IsBound_140130AE0(unsigned action, unsigned mode)
{
    U16 key = 0xffff;
    if ((unsigned)(mode - 2) > 3)
        Find(key, g_00000001418FA580, g_00000001418FA580 + 138, action, mode);
    else
        Find(key, g_00000001418F87D0, g_00000001418F87D0 + 138, action, mode);
    return key != 0xffff;
}

// The display text of the first mode that binds the action: modes 1 and 0, or 2 to 5 when the flag at 0x141DCF25F is set.
// 0x0000000140130AE0
const char* sub_0000000140130AE0(unsigned action, bool bFlags)
{
    const char* szText = nullptr;
    if (!g_0000000141DCF25F)
    {
        if (IsBound_140130AE0(action, 1))
            szText = sub_0000000140130810(action, 1, bFlags);
        else if (IsBound_140130AE0(action, 0))
            szText = sub_0000000140130810(action, 0, bFlags);
    }
    else
    {
        if (IsBound_140130AE0(action, 2))
            szText = sub_0000000140130810(action, 2, bFlags);
        else if (IsBound_140130AE0(action, 3))
            szText = sub_0000000140130810(action, 3, bFlags);
        else if (IsBound_140130AE0(action, 4))
            szText = sub_0000000140130810(action, 4, bFlags);
        else if (IsBound_140130AE0(action, 5))
            szText = sub_0000000140130810(action, 5, bFlags);
    }
    return szText;
}
