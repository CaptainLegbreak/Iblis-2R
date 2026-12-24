#include "D2Assert.h"
#include <string.h>

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
unsigned int sub_00000001407A72E0();   // 0x00000001407A72E0
void sub_0000000140120240(const unsigned char* pData, unsigned long long nSize);   // 0x0000000140120240

extern int g_0000000141C7909C;   // 0x0000000141C7909C
extern unsigned int g_0000000141DD2384;   // 0x0000000141DD2384
extern unsigned short g_0000000141C78131;   // 0x0000000141C78131
extern char g_0000000141C78ADA[];   // 0x0000000141C78ADA

struct Service_1401203D0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10();
    virtual void Added0();
    virtual unsigned char GetValue();   // +0x60
};

struct SteamId_1401203D0
{
    unsigned long long nId;
};

struct SteamUser_1401203D0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual SteamId_1401203D0 GetSteamID();   // +0x10
};

struct Context_1401203D0
{
    SteamUser_1401203D0* pUser;
};

struct Client_1401203D0
{
    char unk0x00[0x80];
    Context_1401203D0* (*pfnContextInit)(void* pContextData);   // 0x80
};

struct sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0
// iblis: differs the Steam client table, seen here through its context-init entry at +0x80
extern char g_000000014189CDE8[];   // 0x000000014189CDE8
extern Context_1401203D0 g_000000014189CDF8;   // 0x000000014189CDF8

#pragma pack(push, 1)
struct Packet_1401203D0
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

static __forceinline Context_1401203D0* Context_1401203D0_Get()
{
    if ((*(Client_1401203D0**)&g_0000000141E51BB0))
    {
        Context_1401203D0* (*pfnContextInit)(void* pContextData) = (*(Client_1401203D0**)&g_0000000141E51BB0)->pfnContextInit;
        return pfnContextInit(g_000000014189CDE8);
    }
    return &g_000000014189CDF8;
}

static __forceinline unsigned long long SteamId_1401203D0_Get()
{
    SteamUser_1401203D0* pUser = Context_1401203D0_Get()->pUser;
    if (!pUser)
        return ~0ull;
    return pUser->GetSteamID().nId;
}

// Sends the 'h' packet: a value from the registry's service, a fixed word, the current stamp, the Steam id (or -1
// without a Steam user) and up to 60 characters of the name, zero-filled.
// 0x00000001401203D0
void sub_00000001401203D0()
{
    g_0000000141DD2384 = 0;
    D2_ASSERT((unsigned)(g_0000000141C7909C - 1) > 1);
    Packet_1401203D0 tPacket;
    tPacket.nType = 'h';
    tPacket.nValue = ((Service_1401203D0*)((char*)sub_0000000140B8B7B0() + 0x5085B8))->GetValue();
    tPacket.nWord = g_0000000141C78131;
    tPacket.nZero = 0;
    tPacket.nStamp = sub_00000001407A72E0();
    tPacket.nSteamId = SteamId_1401203D0_Get();
    memset(tPacket.szName, 0, sizeof(tPacket.szName));
    unsigned long long nLength = strlen(g_0000000141C78ADA);
    nLength = nLength < 0x3C ? nLength : 0x3C;
    memcpy(tPacket.szName, g_0000000141C78ADA, nLength);
    tPacket.szName[nLength] = 0;
    sub_0000000140120240((const unsigned char*)&tPacket, sizeof(tPacket));
}
