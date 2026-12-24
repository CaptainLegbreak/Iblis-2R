#include "D2Assert.h"
#include <string.h>

struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pName);   // 0x28
};
extern char g_0000000141915830[];   // 0x0000000141915830
struct Target_140313930
{
    int nId;                            // 0x00
};
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

#pragma pack(push, 1)
struct Message_1403112B0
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
struct Packet_1403112B0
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
inline char* WriteString_1403112B0(char* pDest, const char* szSource, unsigned long long nMax)
{
    unsigned long long nLength = strlen(szSource);
    unsigned long long nCount = nLength < nMax ? nLength : nMax;
    memcpy(pDest, szSource, nCount);
    pDest[nCount] = 0;
    return pDest + nLength + 1;
}

// Sends a chat message (header, sender name and text) to a client.
// 0x00000001403112B0
void sub_00000001403112B0(Target_140313930* pClient, Message_1403112B0* pMessage)
{
    D2_ASSERT(strlen(pMessage->szMessage) < 0x100);
    if (pMessage->szMessage[0xFF])
        pMessage->szMessage[0xFF] = 0;
    Packet_1403112B0 tPacket;
    tPacket.nCommand = pMessage->nCommand;
    tPacket.n01 = pMessage->n01;
    tPacket.n02 = pMessage->n02;
    tPacket.n03 = pMessage->n03;
    tPacket.n04 = pMessage->n04;
    tPacket.n08 = pMessage->n08;
    tPacket.n09 = pMessage->n09;
    char* pNext = WriteString_1403112B0(tPacket.aStrings, pMessage->szName, 0x3C);
    pNext = WriteString_1403112B0(pNext, pMessage->szMessage, 0xFF);
    if (pClient)
    {
        sub_00000001403147B0(pClient);
        StringRange_140313930 tRange = { (const char*)&tPacket, pNext };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nId, &tRange);
    }
}
