// 0x0000000141243190  appends a single final WebSocket frame with the given opcode and payload to the connection's
// output buffer; the payload is masked unless this end is the server.

struct FrameHeader_141246AF0
{
    bool bFin;                          // 0x00
    bool bRsv1;                         // 0x01
    bool bRsv2;                         // 0x02
    bool bRsv3;                         // 0x03
    unsigned char nOpcode;              // 0x04
    bool bMasked;                       // 0x05
    unsigned int nMaskKey;              // 0x08
    unsigned long long nPayloadLength;  // 0x10
};

// The original's header local has no /GS cookie, so its type was not a GS buffer (a pointer-free aggregate over
// 8 bytes); this wrapper with a pointer member reproduces that without changing the layout.
struct FrameHeaderLocal_141243190
{
    union
    {
        FrameHeader_141246AF0 tHeader;
        const void* apUnused[3];
    };
};

bool sub_0000000141246AF0(const FrameHeader_141246AF0* pHeader, const void* pPayload, unsigned long long nPayloadSize, unsigned char* pOut, unsigned long long nOutSize);   // 0x0000000141246AF0

struct Buffer_1405D5220
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};

void sub_00000001405D5220(Buffer_1405D5220* pThis, unsigned long long nSize);   // 0x00000001405D5220

struct Connection_141243190
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsServer();
    char aUnknown08[0x1C0 - 0x08];
    Buffer_1405D5220 tOutput;               // 0x1C0

    void SendFrame(unsigned char nOpcode, const void* pPayload, unsigned long long nLength);
};

// 0x0000000141243190
void Connection_141243190::SendFrame(unsigned char nOpcode, const void* pPayload, unsigned long long nLength)
{
    FrameHeaderLocal_141243190 tLocal;
    FrameHeader_141246AF0& tHeader = tLocal.tHeader;
    tHeader.bFin = true;
    tHeader.bRsv1 = false;
    tHeader.bRsv2 = false;
    tHeader.bRsv3 = false;
    tHeader.nMaskKey = 0;
    tHeader.nOpcode = nOpcode;
    bool bMasked = false;
    if (!IsServer())
        bMasked = true;
    tHeader.nPayloadLength = nLength;
    tHeader.bMasked = bMasked;
    unsigned long long nBits = 16;
    if (nLength >= 0x7E)
        nBits = nLength < 0xFFFF ? 32 : 80;
    unsigned long long nFrameSize = ((bMasked ? nBits + 32 : nBits) >> 3) + nLength;
    unsigned long long nOffset = tOutput.nSize;
    sub_00000001405D5220(&tOutput, nOffset + nFrameSize);
    sub_0000000141246AF0(&tHeader, pPayload, nLength, (unsigned char*)tOutput.pData + nOffset, nFrameSize);
}
