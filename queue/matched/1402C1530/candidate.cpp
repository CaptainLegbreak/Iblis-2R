#include "D2Assert.h"

extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned long long nSize);
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

// One part of a character's save that waits to be sent.
struct SaveSection_1402C1530
{
    unsigned char* pData;                   // 0x00
    int nSize;                              // 0x08
    char pad0C[0xC];
};
struct Client_1402C1530
{
    int nId;                                // 0x000
    char pad004[0x27C];
    SaveSection_1402C1530* pSections;       // 0x280
    unsigned long long nSections;           // 0x288
    char pad290[0x250];
    unsigned int nFlags;                    // 0x4E0
};
void sub_00000001402EA280(Client_1402C1530* pClient);   // 0x00000001402EA280

struct StringRange_140313930
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pData);
};
extern char g_0000000141915830[];   // 0x0000000141915830

#pragma pack(push, 1)
struct PacketB3_1402C1530
{
    unsigned char nHeader;                  // 0x000
    unsigned char nSize;                    // 0x001
    unsigned char bFirst;                   // 0x002
    unsigned char aData[0xFF];              // 0x003
};
#pragma pack(pop)

inline bool HasSaveData(Client_1402C1530* pClient)
{
    D2_ASSERT(pClient);
    return (pClient->nFlags & 0x10) && pClient->nSections != 0;
}
inline unsigned char* GetSaveSection(Client_1402C1530* pClient, unsigned long long nSection)
{
    if (nSection >= pClient->nSections)
        return nullptr;
    return pClient->pSections[nSection].pData;
}
inline int GetSaveSectionSize(Client_1402C1530* pClient, unsigned long long nSection) { return pClient->pSections[nSection].nSize; }
inline void SendPacket(int nClient, const PacketB3_1402C1530& tPacket)
{
    StringRange_140313930 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + tPacket.nSize + 3 };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(nClient, &tRange);
}
inline void SendSaveSection(Client_1402C1530* pClient, const unsigned char* pData, unsigned long long nSize)
{
    PacketB3_1402C1530 tPacket = { 0xB3, 0, 1 };
    while (nSize)
    {
        tPacket.nSize = static_cast<unsigned char>(nSize < 0xFF ? nSize : 0xFF);
        memcpy(tPacket.aData, pData, tPacket.nSize);
        SendPacket(pClient->nId, tPacket);
        pData += tPacket.nSize;
        tPacket.bFirst = 0;
        nSize -= tPacket.nSize;
    }
}

// Sends a client the parts of its save that still wait, then the packet that ends them, and clears them.
// 0x00000001402C1530
void sub_00000001402C1530(void* pGame, Client_1402C1530* pClient)
{
    if (!HasSaveData(pClient))
        return;
    unsigned long long nSection = 0;
    while (unsigned char* const pData = GetSaveSection(pClient, nSection))
    {
        const unsigned long long nThis = nSection++;
        SendSaveSection(pClient, pData, static_cast<long long>(GetSaveSectionSize(pClient, nThis)));
    }
    PacketB3_1402C1530 tEnd = { 0xB3, 0, 0 };
    SendPacket(pClient->nId, tEnd);
    sub_00000001402EA280(pClient);
}
