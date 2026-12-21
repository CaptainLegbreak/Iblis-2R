// 0x00000001412C7CE0  appends a single final WebSocket frame with the given opcode and payload to the connection's
// output buffer; the payload is masked unless this end is the server.

struct FrameHeader_1412CB640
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
struct FrameHeaderLocal_1412C7CE0
{
    union
    {
        FrameHeader_1412CB640 tHeader;
        const void* apUnused[3];
    };
};

bool sub_00000001412CB640(const FrameHeader_1412CB640* pHeader, const void* pPayload, unsigned long long nPayloadSize, unsigned char* pOut, unsigned long long nOutSize);   // 0x00000001412CB640

struct Buffer_140644B90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};

void sub_0000000140644B90(Buffer_140644B90* pThis, unsigned long long nSize);   // 0x0000000140644B90

struct Connection_1412C7CE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsServer();
    char aUnknown08[0x1C0 - 0x08];
    Buffer_140644B90 tOutput;               // 0x1C0

    void SendFrame(unsigned char nOpcode, const void* pPayload, unsigned long long nLength);
};

// 0x00000001412C7CE0
void Connection_1412C7CE0::SendFrame(unsigned char nOpcode, const void* pPayload, unsigned long long nLength)
{
    FrameHeaderLocal_1412C7CE0 tLocal;
    FrameHeader_1412CB640& tHeader = tLocal.tHeader;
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
    sub_0000000140644B90(&tOutput, nOffset + nFrameSize);
    sub_00000001412CB640(&tHeader, pPayload, nLength, (unsigned char*)tOutput.pData + nOffset, nFrameSize);
}
