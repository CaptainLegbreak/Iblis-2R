struct Device_140B24F10
{
    void** pVtbl;
};

typedef void (*FreeFn_140B24F10)(Device_140B24F10* pDevice, void* pBuffer);

struct Stream_140B24F10
{
    Device_140B24F10* pDevice;   // 0x00
    char pad8[0x78 - 8];
    void* pBuffer;          // 0x78
    char pad80[0x84 - 0x80];
    int nUsed;              // 0x84
    char pad88[0x94 - 0x88];
    int nState;             // 0x94
};

void sub_0000000140BC7C80(Stream_140B24F10* pStream);   // 0x0000000140BC7C80

// 0x0000000140B24F10
void sub_0000000140B24F10(Stream_140B24F10* pStream)
{
    pStream->nState = 0;
    sub_0000000140BC7C80(pStream);
    if (pStream->pBuffer)
    {
        ((FreeFn_140B24F10)pStream->pDevice->pVtbl[0x20 / 8])(pStream->pDevice, pStream->pBuffer);
        pStream->pBuffer = nullptr;
    }
    pStream->nUsed = 0;
}
