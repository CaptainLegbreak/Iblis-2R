// Refreshes the cached values when the source at +0x1D8 is ready: copies its first value and the box built from
// it, then updates the part at +0x288. Always returns true.
struct Pair_140F7ED60
{
    float a[2];
};

struct Box_140F7ED60
{
    float a[4];
};

struct Source_140F7ED60
{
    bool sub_0000000141047DD0();             // 0x0000000141047DD0
    Pair_140F7ED60 sub_0000000141048030();   // 0x0000000141048030
};

Box_140F7ED60 sub_0000000140F79F60(const Source_140F7ED60& rSource);   // 0x0000000140F79F60

struct Part_140F7ED60
{
    void sub_00000001407F3520();   // 0x00000001407F3520
};

struct Owner_140F7ED60
{
    char unk0x000[0x1D8];
    Source_140F7ED60 tSource;        // 0x1D8
    char unk0x1D9[0x1E0 - 0x1D9];
    Pair_140F7ED60 tValue;           // 0x1E0
    char unk0x1E8[0x268 - 0x1E8];
    Box_140F7ED60 tBox;              // 0x268
    char unk0x278[0x288 - 0x278];
    Part_140F7ED60 tPart;            // 0x288
};

// 0x0000000140F7ED60
bool sub_0000000140F7ED60(Owner_140F7ED60* pThis)
{
    if (pThis->tSource.sub_0000000141047DD0())
    {
        pThis->tValue = pThis->tSource.sub_0000000141048030();
        pThis->tBox = sub_0000000140F79F60(pThis->tSource);
    }
    pThis->tPart.sub_00000001407F3520();
    return true;
}
