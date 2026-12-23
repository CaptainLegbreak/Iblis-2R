// One of the engine's settings: when it last changed, and three values that start the same.
template<class T> struct Setting
{
    unsigned long long nChanged;            // 0x00
    char unk0x08[0x20];
    T aValues[3];                           // 0x28
    char unk0x34[4];

    Setting(T tValue) : nChanged(1)
    {
        aValues[0] = tValue;
        aValues[1] = tValue;
        aValues[2] = tValue;
    }
};
struct SettingsVtbl;
extern const SettingsVtbl g_000000014179FDE8;   // 0x000000014179FDE8

struct SettingsBase
{
    const SettingsVtbl* pVtbl;              // 0x000
    int n8;                                 // 0x008
    int nC;                                 // 0x00C

    SettingsBase(int n) : nC(n) { pVtbl = &g_000000014179FDE8; n8 = -1; }
};
struct SoundSettings : SettingsBase
{
    void* p10;                              // 0x010
    void* p18;                              // 0x018
    void* p20;                              // 0x020
    int n28;                                // 0x028
    Setting<int> t30;                       // 0x030
    Setting<int> t68;                       // 0x068
    Setting<int> tA0;                       // 0x0A0
    Setting<float> tD8;                     // 0x0D8
    Setting<float> t110;                    // 0x110
    Setting<int> t148;                      // 0x148
    Setting<float> t180;                    // 0x180
    Setting<int> t1B8;                      // 0x1B8
    Setting<float> t1F0;                    // 0x1F0
    Setting<float> t228;                    // 0x228
    Setting<float> t260;                    // 0x260
    Setting<float> t298;                    // 0x298
    Setting<float> t2D0;                    // 0x2D0
    unsigned long long n308;                // 0x308

    SoundSettings(int nOwner, int n3, int n4, int n5, float f6, float f7, int n8_, float f9, int n10, float f11, float f12, float f13, float f14, float f15);
};

// Sets every setting of a kind of sound to one value.
// 0x0000000140D57030
SoundSettings::SoundSettings(int nOwner, int n3, int n4, int n5, float f6, float f7, int n8_, float f9, int n10, float f11, float f12, float f13, float f14, float f15)
    : SettingsBase(0), p10(nullptr), p18(nullptr), p20(nullptr), n28(0), t30(n3), t68(n4), tA0(0), tD8(f6), t110(f7), t148(n8_), t180(f9), t1B8(n10), t1F0(f11), t228(f12), t260(f13), t298(f14), t2D0(f15), n308(1)
{
}
