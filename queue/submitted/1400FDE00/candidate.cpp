extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(memcpy, strlen)

// The message as it is handed on: fixed fields, then two terminated strings.
struct Message_1400FDE00
{
    unsigned char nA;                   // 0x00
    unsigned char nB;                   // 0x01
    unsigned char nC;                   // 0x02
    unsigned char nD;                   // 0x03
    unsigned int nE;                    // 0x04
    unsigned char nF;                   // 0x08
    unsigned char nG;                   // 0x09
    char szName[61];                    // 0x0A
    char szText[256];                   // 0x47
};
void sub_000000014013B6F0(Message_1400FDE00* pMessage);   // 0x000000014013B6F0

#pragma pack(push, 1)
// The packet: the same fixed fields, then the two strings packed one after the other.
struct Packet_1400FDE00
{
    unsigned char nA;                   // 0x00
    unsigned char nB;                   // 0x01
    unsigned char nC;                   // 0x02
    unsigned char nD;                   // 0x03
    unsigned int nE;                    // 0x04
    unsigned char nF;                   // 0x08
    unsigned char nG;                   // 0x09
    char szStrings[1];                  // 0x0A
};
#pragma pack(pop)

// Copies at most nMax characters of a terminated string and terminates the copy.
inline void CopyString_1400FDE00(char* pDest, const char* pSource, unsigned long long nMax)
{
    unsigned long long nLength = strlen(pSource);
    unsigned long long nCount = nLength < nMax ? nLength : nMax;
    memcpy(pDest, pSource, nCount);
    pDest[nCount] = 0;
}

// Unpacks the packet into a message and handles it.
// 0x00000001400FDE00
void sub_00000001400FDE00(const Packet_1400FDE00* pPacket)
{
    Message_1400FDE00 tMessage;
    tMessage.nA = pPacket->nA;
    tMessage.nB = pPacket->nB;
    tMessage.nC = pPacket->nC;
    tMessage.nD = pPacket->nD;
    tMessage.nE = pPacket->nE;
    tMessage.nF = pPacket->nF;
    tMessage.nG = pPacket->nG;
    const char* pName = pPacket->szStrings;
    CopyString_1400FDE00(tMessage.szName, pName, 60);
    CopyString_1400FDE00(tMessage.szText, pName + strlen(pName) + 1, 255);
    sub_000000014013B6F0(&tMessage);
}
