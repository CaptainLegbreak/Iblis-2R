// 0x000000014087EED0  chat message packet
// D2R-only: builds a text message packet: a zeroed 0x404-byte packet (length, type, then a flag byte and the 0x400-byte text) is
// copied into place, the type set, and the text converted into it by a call D2RLoader redirected into D2RCore
// (sub_000000014087EED0_Unknown stands for the unknown original, given the table at 0x141D16810); its result is the
// length.

struct TextPacket
{
    unsigned short nLength;                          // +0x000
    unsigned char nType;                             // +0x002
    char aData[0x401];                               // +0x003

    TextPacket() : nLength(0), nType(0), aData() {}
};

extern const unsigned char g_0000000141D16810[];   // 0x0000000141D16810

unsigned short sub_000000014087EED0_Unknown(const char* szSource, char* szDest, int nDestSize, int nArg4, int nArg5, int nArg6, const unsigned char** ppTable);

// 0x000000014087EED0
void sub_000000014087EED0(unsigned char nType, const char* szText, TextPacket* pPacket)
{
    *pPacket = TextPacket();
    const unsigned char* pTable = g_0000000141D16810;
    pPacket->nType = nType;
    pPacket->nLength = sub_000000014087EED0_Unknown(szText, &pPacket->aData[1], 0x400, 1, 1, 0, &pTable);
}
