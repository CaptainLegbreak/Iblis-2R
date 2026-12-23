#include "D2Assert.h"
#include <string.h>

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
unsigned int sub_0000000140818400();   // 0x0000000140818400
void sub_0000000140145D30(const unsigned char* pData, unsigned long long nSize);   // 0x0000000140145D30

extern int g_0000000141D68240;   // 0x0000000141D68240
extern unsigned int g_0000000141EC165C;   // 0x0000000141EC165C
extern unsigned short g_0000000141D67341;   // 0x0000000141D67341
extern char g_0000000141D67CEB[];   // 0x0000000141D67CEB

struct Service_140145EC0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10();
    virtual unsigned char GetValue();   // +0x58
};

struct SteamId_140145EC0
{
    unsigned long long nId;
};

struct SteamUser_140145EC0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual SteamId_140145EC0 GetSteamID();   // +0x10
};

struct Context_140145EC0
{
    SteamUser_140145EC0* pUser;
};

struct Client_140145EC0
{
    char unk0x00[0x80];
    Context_140145EC0* (*pfnContextInit)(void* pContextData);   // 0x80
};

struct sub_00000001407B6C00_ClientPtr;
extern sub_00000001407B6C00_ClientPtr g_0000000141F40E20;   // 0x0000000141F40E20
// iblis: differs the Steam client table, seen here through its context-init entry at +0x80
extern char g_000000014198BDE8[];   // 0x000000014198BDE8
extern Context_140145EC0 g_000000014198BDF8;   // 0x000000014198BDF8

#pragma pack(push, 1)
struct Packet_140145EC0
{
    unsigned char nType;                    // 0x00
    unsigned char nValue;                   // 0x01
    unsigned short nWord;                   // 0x02
    unsigned long long nZero;               // 0x04
    unsigned int nStamp;                    // 0x0C
    unsigned long long nSteamId;            // 0x10
    char szName[0x3D];                      // 0x18
};
#pragma pack(pop)

static __forceinline Context_140145EC0* Context_140145EC0_Get()
{
    if ((*(Client_140145EC0**)&g_0000000141F40E20))
    {
        Context_140145EC0* (*pfnContextInit)(void* pContextData) = (*(Client_140145EC0**)&g_0000000141F40E20)->pfnContextInit;
        return pfnContextInit(g_000000014198BDE8);
    }
    return &g_000000014198BDF8;
}

static __forceinline unsigned long long SteamId_140145EC0_Get()
{
    SteamUser_140145EC0* pUser = Context_140145EC0_Get()->pUser;
    if (!pUser)
        return ~0ull;
    return pUser->GetSteamID().nId;
}

// Sends the 'h' packet: a value from the registry's service, a fixed word, the current stamp, the Steam id (or -1
// without a Steam user) and up to 60 characters of the name, zero-filled.
// 0x0000000140145EC0
void sub_0000000140145EC0()
{
    g_0000000141EC165C = 0;
    D2_ASSERT((unsigned)(g_0000000141D68240 - 1) > 1);
    Packet_140145EC0 tPacket;
    tPacket.nType = 'h';
    tPacket.nValue = ((Service_140145EC0*)((char*)sub_0000000140C062C0() + 0x5085B8))->GetValue();
    tPacket.nWord = g_0000000141D67341;
    tPacket.nZero = 0;
    tPacket.nStamp = sub_0000000140818400();
    tPacket.nSteamId = SteamId_140145EC0_Get();
    memset(tPacket.szName, 0, sizeof(tPacket.szName));
    unsigned long long nLength = strlen(g_0000000141D67CEB);
    nLength = nLength < 0x3C ? nLength : 0x3C;
    memcpy(tPacket.szName, g_0000000141D67CEB, nLength);
    tPacket.szName[nLength] = 0;
    sub_0000000140145D30((const unsigned char*)&tPacket, sizeof(tPacket));
}
