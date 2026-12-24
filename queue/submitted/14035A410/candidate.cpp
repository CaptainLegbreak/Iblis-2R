#include "D2Assert.h"
#include <cstring>

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

// The game server's client, seen through the fields used here.
struct Item
{
    char unk0x000[0x2F1];
    uint8_t bEnabled;                       // 0x2F1
    char unk0x2F2[0xA90 - 0x2F2];
    uint8_t nState;                         // 0xA90
};

struct AreaEntry_14035A410
{
    int id;                                 // 0x00
    int nValue;                             // 0x04
    int unk0x08;                            // 0x08
    uint8_t nKind;                          // 0x0C
    char unk0x0D[3];
};

struct Game
{
    char unk0x0000[0x104];
    uint8_t difficulty;                    // 0x104
    char unk0x0105;
    uint8_t version;                        // 0x106
    char unk0x0107[0x1D0 - 0x107];
    Item* items[(0x5820 - 0x1D0) / 8];      // 0x1D0
    AreaEntry_14035A410* data;                            // 0x5820
    unsigned long long size;                // 0x5828
};

struct Target_14035EB80
{
    int nId;                                // 0x000
    char unk0x004[0x2E0 - 0x004];
    Game* pSession;                            // 0x2E0
};

struct StringRange_14035EB80
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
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
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
int sub_0000000140334B10(Game* game, int id, uint8_t index, int alternate);   // 0x0000000140334B10
// iblis: differs it returns the value 0x140334BE0 leaves in eax; the recorded definition forwards that call without naming the result

struct LevelRecord
{
    uint8_t nKind;                          // 0x00
    uint8_t nState;                         // 0x01
    uint16_t nId;                           // 0x02
    uint16_t nValue;                        // 0x04
    uint16_t nCost;                         // 0x06
};

struct Packet_14035A410
{
    uint8_t nHeader;                        // 0x00
    uint8_t nCount;                         // 0x01
    uint16_t nPage;                         // 0x02
    uint16_t nPages;                        // 0x04
    LevelRecord aRecords[63];               // 0x06
};

inline void Send(Target_14035EB80* pTarget, const void* pData, const void* pEnd)
{
    sub_000000014035FA10(pTarget);
    StringRange_14035EB80 tRange = {static_cast<const char*>(pData), static_cast<const char*>(pEnd)};
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nId, &tRange);
}

inline uint8_t GetState(Game* pGame, int nId)
{
    Item* pItem = pGame->items[nId];
    if (pItem && pItem->bEnabled)
        return pItem->nState;
    return 0;
}

inline int Max(int a, int b)
{
    return a > b ? a : b;
}

// Sends a client the game's list of entries, 63 to a packet.
// 0x000000014035A410
void sub_000000014035A410(Target_14035EB80* pTarget)
{
    D2_ASSERT(pTarget);
    Game* pGame = pTarget->pSession;
    Packet_14035A410 tPacket = {};
    tPacket.nHeader = 0x70;
    tPacket.nPages = static_cast<unsigned int>(Max(static_cast<int>(pGame->size) - 1, 0)) / 63 + 1;
    tPacket.nCount = 0;
    tPacket.nPage = 1;
    unsigned int nCount = 0;
    for (AreaEntry_14035A410 *p = pGame->data, *pEnd = p + pGame->size; p != pEnd; ++p)
    {
        
        tPacket.aRecords[nCount].nId = p->id;
        tPacket.aRecords[nCount].nValue = p->nValue;
        tPacket.aRecords[nCount].nCost = sub_0000000140334B10(pGame, p->id, pGame->difficulty, pGame->version != 1);
        tPacket.aRecords[nCount].nKind = p->nKind;
        tPacket.aRecords[nCount].nState = GetState(pGame, p->id);
        ++nCount;
        ++tPacket.nCount;
        if (nCount >= 63)
        {
            Send(pTarget, &tPacket, &tPacket.aRecords[nCount]);
            memset(tPacket.aRecords, 0, sizeof(tPacket.aRecords));
            tPacket.nCount = 0;
            nCount = 0;
            ++tPacket.nPage;
        }
    }
    Send(pTarget, &tPacket, &tPacket.aRecords[nCount]);
}
