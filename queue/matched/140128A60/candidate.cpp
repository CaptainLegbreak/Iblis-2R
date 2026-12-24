void sub_000000014009F9C0(const char* szFormat, ...);   // 0x000000014009F9C0

extern bool g_0000000141DEBB1C;   // 0x0000000141DEBB1C
extern bool g_0000000141DEBB1D;   // 0x0000000141DEBB1D

// Frames drawn and the time they took, since the counter was turned on.
struct FrameCount_140128A60
{
    unsigned int nFrames;   // 0x00
    unsigned int nTime;     // 0x04
};
extern FrameCount_140128A60 g_0000000141E69C78;   // 0x0000000141E69C78

// Turns the frame rate display on or off, once per key press.
// 0x0000000140128A60
void sub_0000000140128A60()
{
    if (g_0000000141DEBB1D || !g_0000000141DEBB1C)
    {
        g_0000000141DEBB1D = false;
        g_0000000141DEBB1C = !g_0000000141DEBB1C;
        if (g_0000000141DEBB1C)
        {
            g_0000000141E69C78.nFrames = 0;
            g_0000000141E69C78.nTime = 0;
        }
        sub_000000014009F9C0("Drawing FPS: %s", g_0000000141DEBB1C ? "Enabled" : "Disabled");
    }
    g_0000000141DEBB1D = true;
}
