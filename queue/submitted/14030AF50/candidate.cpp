// 0x000000014030AF50: sSendClientShare: sends the source client's share data to the target client as packet 0x78
// with the source player's unit id (or -1).
#include "D2Assert.h"
extern "C" void* __cdecl memset(void*, int, unsigned long long);
extern "C" void* __cdecl memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(memset, memcpy)

struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;
    unsigned int dwClassId;
    unsigned int id;
};
D2UnitStrc* sub_00000001403772D0(D2GameStrc* game, int type, int id);   // 0x00000001403772D0

void sub_00000001407D03D0(const char* szLogName, const char* szFormat, ...);   // 0x00000001407D03D0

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
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char pad004[0x298];
    int nUnitType;                          // 0x29C
    int nUnitId;                            // 0x2A0
    char pad2A4[0x04];
    D2UnitStrc* pPlayer;                    // 0x2A8
    char pad2B0[0x30];
    D2GameStrc* pGame;                      // 0x2E0
    char pad2E8[0x228];
    unsigned int dwFlags;                   // 0x510
    char pad514[0x49C];
    unsigned char* pShareData;              // 0x9B0
    unsigned char nShareLength;             // 0x9B8
};
struct Target_14035EB80;
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

__forceinline D2UnitStrc* GetPlayer(D2ClientStrc* pClient)
{
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_00000001403772D0(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}

struct ShareData_14030AF50
{
    unsigned char nKind;
    unsigned char nSubKind;
    unsigned char nLength;
    unsigned char aData[0xFF];
};

#pragma pack(push, 1)
struct SharePacket_14030AF50
{
    unsigned char nCommand;                 // 0x00
    unsigned int dwUnitId;                  // 0x01
    unsigned char nSubKind;                 // 0x05
    unsigned char nLength;                  // 0x06
    unsigned char aData[0xFF];              // 0x07
};
#pragma pack(pop)

// 0x000000014030AF50
void sub_000000014030AF50(const char* szLogName, D2ClientStrc* pTarget, D2ClientStrc* pSource)
{
    if (!pTarget || !pSource || !GetPlayer(pTarget) || !GetPlayer(pSource))
    {
        sub_00000001407D03D0(szLogName, "sSendClientShare: Failing to send share, source or target isn't valid");
        return;
    }
    unsigned char nLength = pSource->nShareLength;
    unsigned char* pShare = pSource->pShareData;
    D2UnitStrc* pPlayer = GetPlayer(pSource);
    unsigned int dwUnitId = pPlayer ? pPlayer->id : 0xFFFFFFFF;
    if (!nLength)
    {
        sub_00000001407D03D0(szLogName, "sSendClientShare: Failing to send share, source has no share data");
        return;
    }
    unsigned char abPacket[sizeof(SharePacket_14030AF50)];
    ShareData_14030AF50 tShare;
    memset(&tShare, 0, sizeof(tShare));
    memcpy(&tShare, pShare, nLength);
    SharePacket_14030AF50& tPacket = *reinterpret_cast<SharePacket_14030AF50*>(abPacket);
    memset(tPacket.aData, 0, sizeof(tPacket.aData));
    tPacket.nSubKind = tShare.nSubKind;
    tPacket.nCommand = 0x78;
    tPacket.dwUnitId = dwUnitId;
    tPacket.nLength = tShare.nLength;
    memcpy(tPacket.aData, tShare.aData, tShare.nLength);
    unsigned long long nSize = tPacket.nLength;
    sub_000000014035FA10(reinterpret_cast<Target_14035EB80*>(pTarget));
    StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(abPacket), reinterpret_cast<const char*>(tPacket.aData) + nSize };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nClientId, &tRange);
}
