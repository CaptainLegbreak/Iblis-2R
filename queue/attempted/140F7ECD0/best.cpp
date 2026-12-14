// Refreshes the cached values when the source at +0x158 is ready: copies its first value and the box built from
// it, then updates the part at +0x288. Always returns true.
struct Pair_140F7ECD0
{
    float a[2];

    Pair_140F7ECD0& operator=(const Pair_140F7ECD0& r) { *reinterpret_cast<double*>(a) = *reinterpret_cast<const double*>(r.a); return *this; }
};

struct Box_140F7ECD0
{
    float a[4];
};

struct Source_140F7ECD0
{
    bool sub_0000000141047DD0();             // 0x0000000141047DD0
    Pair_140F7ECD0 sub_0000000141048030();   // 0x0000000141048030
};

Box_140F7ECD0 sub_0000000140F79F60(const Source_140F7ECD0& rSource);   // 0x0000000140F79F60

struct Part_140F7ECD0
{
    void sub_00000001407F3520();   // 0x00000001407F3520
};

struct Owner_140F7ECD0
{
    char unk0x000[0x158];
    Source_140F7ECD0 tSource;        // 0x158
    char unk0x159[0x160 - 0x159];
    Pair_140F7ECD0 tValue;           // 0x160
    char unk0x168[0x258 - 0x168];
    Box_140F7ECD0 tBox;              // 0x258
    char unk0x268[0x288 - 0x268];
    Part_140F7ECD0 tPart;            // 0x288
};

// 0x0000000140F7ECD0
bool sub_0000000140F7ECD0(Owner_140F7ECD0* pThis)
{
    if (pThis->tSource.sub_0000000141047DD0())
    {
        pThis->tValue = pThis->tSource.sub_0000000141048030();
        pThis->tBox = sub_0000000140F79F60(pThis->tSource);
    }
    pThis->tPart.sub_00000001407F3520();
    return true;
}
