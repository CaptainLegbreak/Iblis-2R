void sub_00000001400B07D0(const char* szFormat, ...);   // 0x00000001400B07D0

extern bool g_0000000141EDADBC;   // 0x0000000141EDADBC
extern bool g_0000000141EDADBD;   // 0x0000000141EDADBD

// Frames drawn and the time they took, since the counter was turned on.
struct FrameCount_140153AE0
{
    unsigned int nFrames;   // 0x00
    unsigned int nTime;     // 0x04
};
extern FrameCount_140153AE0 g_0000000141F58EE8;   // 0x0000000141F58EE8

// Turns the frame rate display on or off, once per key press.
// 0x0000000140153AE0
void sub_0000000140153AE0()
{
    if (g_0000000141EDADBD || !g_0000000141EDADBC)
    {
        g_0000000141EDADBD = false;
        g_0000000141EDADBC = !g_0000000141EDADBC;
        if (g_0000000141EDADBC)
        {
            g_0000000141F58EE8.nFrames = 0;
            g_0000000141F58EE8.nTime = 0;
        }
        sub_00000001400B07D0("Drawing FPS: %s", g_0000000141EDADBC ? "Enabled" : "Disabled");
    }
    g_0000000141EDADBD = true;
}
