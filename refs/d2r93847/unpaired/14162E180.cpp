// 0x000000014162E180
// D2R-only: the object's scaled value: 0x14162DDF0's value times the factor at +0xA4 while flag 1 of +0x80 is set,
// else 0. Written from the disassembly.

struct Object14162E180
{
    unsigned char pad00[0x80];
    unsigned char nFlags;                              // +0x80
    unsigned char pad81[0xA4 - 0x81];
    float fFactor;                                     // +0xA4

    float sub_000000014162DDF0();   // 0x000000014162DDF0
    float sub_000000014162E180();
};

// 0x000000014162E180
float Object14162E180::sub_000000014162E180()
{
    if (nFlags & 1)
        return sub_000000014162DDF0() * fFactor;

    return 0.0f;
}
