struct Device_1415B54E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pBuffer);
};

struct Stream_1415B54E0
{
    Device_1415B54E0* pDevice;                     // 0x00
    char pad08[0x78 - 0x08];
    void* pBuffer;                          // 0x78
    char pad80[0x84 - 0x80];
    int nUsed;                              // 0x84
    char pad88[0x94 - 0x88];
    int nState;                             // 0x94
};

void sub_0000000140BC7C80(Stream_1415B54E0* pStream);   // 0x0000000140BC7C80
extern Stream_1415B54E0 g_0000000141E16AB0;   // 0x0000000141E16AB0

// 0x00000001415B54E0
void sub_00000001415B54E0()
{
    g_0000000141E16AB0.nState = 0;
    sub_0000000140BC7C80(&g_0000000141E16AB0);
    if (g_0000000141E16AB0.pBuffer)
    {
        g_0000000141E16AB0.pDevice->Free(g_0000000141E16AB0.pBuffer);
        g_0000000141E16AB0.pBuffer = nullptr;
    }
    g_0000000141E16AB0.nUsed = 0;
}
