// A curve or handle's update after a change of scale: every stored position that depends on the scale is moved so that
// its distance from the base keeps its size on screen.
struct Object_140D85F30
{
    char _unk0x00[0x80];
    unsigned int dwFlags;                   // 0x80
    float fBase;                            // 0x84
    char _unk0x88[8];
    float fScale;                           // 0x90
    char _unk0x94[0xC];
    float fA0;                              // 0xA0
    char _unk0xA4[4];
    float fA8;                              // 0xA8
    float fAC;                              // 0xAC
    char _unk0xB0[4];
    float fB4;                              // 0xB4
    float fB8;                              // 0xB8

    float Rescale(float f, float fNew) const
    {
        const float fB = fBase;
        float d = (f - fB) * fScale;
        if (fNew != 0.0f)
            d /= fNew;
        d += fB;
        return d;
    }
    bool Has(int n) const { return (dwFlags >> n) & 1; }
    void sub_0000000140D85F30(float fNewScale);   // 0x0000000140D85F30
};

// 0x0000000140D85F30
void Object_140D85F30::sub_0000000140D85F30(float fNewScale)
{
    if ((dwFlags & 0x42) == 0x42)
        fA0 = Rescale(fA0, fNewScale);
    if (Has(7))
    {
        if (Has(3))
        {
            fA8 = Rescale(fA8, fNewScale);
            fAC = Rescale(fAC, fNewScale);
        }
        if (Has(4))
        {
            fB4 = Rescale(fB4, fNewScale);
            fB8 = Rescale(fB8, fNewScale);
        }
    }
    fScale = fNewScale;
}
