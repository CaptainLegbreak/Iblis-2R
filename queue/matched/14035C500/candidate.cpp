#include "D2Assert.h"
#include <string.h>

struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);   // 0x28
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30
struct Target_14035EB80
{
    int nId;                            // 0x00
};
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

#pragma pack(push, 1)
struct Message_14035C500
{
    unsigned char nCommand;             // 0x00
    unsigned char n01;                  // 0x01
    unsigned char n02;                  // 0x02
    unsigned char n03;                  // 0x03
    unsigned int n04;                   // 0x04
    unsigned char n08;                  // 0x08
    unsigned char n09;                  // 0x09
    char szName[0x3D];                  // 0x0A
    char szMessage[0x100];              // 0x47
};
struct Packet_14035C500
{
    unsigned char nCommand;             // 0x00
    unsigned char n01;                  // 0x01
    unsigned char n02;                  // 0x02
    unsigned char n03;                  // 0x03
    unsigned int n04;                   // 0x04
    unsigned char n08;                  // 0x08
    unsigned char n09;                  // 0x09
    char aStrings[0x146];               // 0x0A
};
#pragma pack(pop)

// Copies the string, cut to nMax characters, and returns where the next string goes (after the whole string).
inline char* WriteString_14035C500(char* pDest, const char* szSource, unsigned long long nMax)
{
    unsigned long long nLength = strlen(szSource);
    unsigned long long nCount = nLength < nMax ? nLength : nMax;
    memcpy(pDest, szSource, nCount);
    pDest[nCount] = 0;
    return pDest + nLength + 1;
}

// Sends a chat message (header, sender name and text) to a client.
// 0x000000014035C500
void sub_000000014035C500(Target_14035EB80* pClient, Message_14035C500* pMessage)
{
    D2_ASSERT(strlen(pMessage->szMessage) < 0x100);
    if (pMessage->szMessage[0xFF])
        pMessage->szMessage[0xFF] = 0;
    Packet_14035C500 tPacket;
    tPacket.nCommand = pMessage->nCommand;
    tPacket.n01 = pMessage->n01;
    tPacket.n02 = pMessage->n02;
    tPacket.n03 = pMessage->n03;
    tPacket.n04 = pMessage->n04;
    tPacket.n08 = pMessage->n08;
    tPacket.n09 = pMessage->n09;
    char* pNext = WriteString_14035C500(tPacket.aStrings, pMessage->szName, 0x3C);
    pNext = WriteString_14035C500(pNext, pMessage->szMessage, 0xFF);
    if (pClient)
    {
        sub_000000014035FA10(pClient);
        StringRange_14035EB80 tRange = { (const char*)&tPacket, pNext };
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nId, &tRange);
    }
}
