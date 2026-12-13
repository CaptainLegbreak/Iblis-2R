struct Device_1415ADD60
{
    void** pVtbl;
};

typedef void (*FreeFn_1415ADD60)(Device_1415ADD60* pDevice, void* pBuffer);

struct Stream_1415ADD60
{
    Device_1415ADD60* pDevice;   // 0x00
    char pad8[0x78 - 8];
    void* pBuffer;          // 0x78
    char pad80[0x84 - 0x80];
    int nUsed;              // 0x84
    char pad88[0x94 - 0x88];
    int nState;             // 0x94
};

void sub_0000000140BC7C80(Stream_1415ADD60* pStream);   // 0x0000000140BC7C80
extern Stream_1415ADD60 g_0000000141E11A60;   // 0x0000000141E11A60

// 0x00000001415ADD60
void sub_00000001415ADD60()
{
    g_0000000141E11A60.nState = 0;
    sub_0000000140BC7C80(&g_0000000141E11A60);
    if (g_0000000141E11A60.pBuffer)
    {
        ((FreeFn_1415ADD60)g_0000000141E11A60.pDevice->pVtbl[0x20 / 8])(g_0000000141E11A60.pDevice, g_0000000141E11A60.pBuffer);
        g_0000000141E11A60.pBuffer = nullptr;
    }
    g_0000000141E11A60.nUsed = 0;
}
