// Picks the color of a row in the controls screen: one for the row being edited, one for an action that has a key in
// this column, one for an action that has a key in the other column only, and one for an action with no key.

typedef unsigned short U16;

#pragma pack(push, 1)
struct Binding
{
    unsigned action;                        // 0x00
    U16 key;                                // 0x04
    unsigned mode;                          // 0x06
};
#pragma pack(pop)

struct Screen_140C89BF0
{
    char _unk0x00[0x190];
    bool bSecondColumn;                     // 0x190
    char _unk0x191[0x3];
    int nEditedAction;                      // 0x194
};

struct Color_140C89BF0
{
    float fValues[4];
};

struct Row_140C89BF0
{
    char _unk0x00[0x558];
    Color_140C89BF0 colorEdited;            // 0x558
    Color_140C89BF0 colorBound;             // 0x568
    Color_140C89BF0 colorOther;             // 0x578
    Color_140C89BF0 colorFree;              // 0x588
    char _unk0x598[0x8];
    int nAction;                            // 0x5A0
    char _unk0x5A4[0x4];
    Screen_140C89BF0* pScreen;              // 0x5A8
};

extern Binding g_00000001418FA580[138];     // 0x00000001418FA580
extern Binding g_00000001418F87D0[138];     // 0x00000001418F87D0

struct Widget;
struct Owner_140C85690;
Widget* sub_0000000140C85690(Owner_140C85690* pOwner);   // 0x0000000140C85690

// The key bound to an action, or 0xFFFF. Modes 2 to 5 have a table of their own.
__forceinline U16 GetKey(unsigned nAction, unsigned nMode)
{
    U16 nKey = 0xFFFF;
    if (nMode == 2 || nMode == 3 || nMode == 4 || nMode == 5)
    {
        for (int i = 0; i < 138; ++i)
        {
            const Binding& binding = g_00000001418F87D0[i];
            if (binding.action == nAction && binding.mode == nMode)
            {
                nKey = binding.key;
                break;
            }
        }
    }
    else
    {
        for (int i = 0; i < 138; ++i)
        {
            const Binding& binding = g_00000001418FA580[i];
            if (binding.action == nAction && binding.mode == nMode)
            {
                nKey = binding.key;
                break;
            }
        }
    }
    return nKey;
}

__forceinline bool HasKey(unsigned nAction, unsigned nMode)
{
    return GetKey(nAction, nMode) != 0xFFFF;
}

// 0x0000000140C89BF0
Color_140C89BF0* sub_0000000140C89BF0(Row_140C89BF0* pRow, bool bSecondColumn)
{
    if ((sub_0000000140C85690((Owner_140C85690*)pRow->pScreen) == (Widget*)pRow && pRow->pScreen->bSecondColumn == bSecondColumn)
        || pRow->pScreen->nEditedAction == pRow->nAction)
        return &pRow->colorEdited;
    if (HasKey(pRow->nAction, bSecondColumn ? 1 : 0))
        return &pRow->colorBound;
    if (HasKey(pRow->nAction, !bSecondColumn ? 1 : 0))
        return &pRow->colorOther;
    return &pRow->colorFree;
}
