#include "D2Assert.h"
#include <string.h>

struct D2GameStrc;

struct ItemData_14035D020
{
    unsigned char aUnk00[0x18];
    unsigned int dwFlags;            // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                  // 0x00
    int dwClassId;                   // 0x04
    int id;                          // 0x08
    int dwMode;                      // 0x0C
    ItemData_14035D020* pItemData;   // 0x10
};

struct Target_14035EB80
{
    int nId;                         // 0x000
    char pad4[0x298];
    int type;                        // 0x29C
    int id;                          // 0x2A0
    char pad2A4[4];
    D2UnitStrc* unit;                // 0x2A8
    char pad2B0[0x30];
    D2GameStrc* pSession;            // 0x2E0
    char pad2E8[0x228];
    unsigned flags;                  // 0x510
};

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

struct BitWriter_14032E870
{
    void* pData;                     // 0x00
    long long nBitCount;    // 0x08
    long long nBytePos;     // 0x10
    long long nBitPos;      // 0x18
    int nError;                      // 0x20
};

extern void* g_0000000141731C28[];   // 0x0000000141731C28
struct Callback_14032E870
{
    void** pVtbl;
};

#pragma pack(push, 1)
struct ItemPacket_14035D020
{
    unsigned char nCommand;          // 0x00
    unsigned char nAction;           // 0x01
    unsigned char nSize;             // 0x02
    unsigned char nComponent;        // 0x03
    int nItemId;                     // 0x04
    unsigned char aItem[0xF4];       // 0x08
};
#pragma pack(pop)

D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nId);   // 0x00000001403772D0
unsigned char sub_0000000140283DD0(D2UnitStrc* pPlayer, D2UnitStrc* pItem);   // 0x0000000140283DD0
int sub_000000014027C790(D2UnitStrc* pItem, BitWriter_14032E870* pWriter, int nA, int nB, int nC, Callback_14032E870* pCallback);   // 0x000000014027C790
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
struct Client;
struct Unit;
int sub_000000014035CF20(Client* client, Unit* item, int flags);   // 0x000000014035CF20

inline D2UnitStrc* Resolve(Target_14035EB80* target)
{
    D2_ASSERT(target);
    if (target->flags & 1)
        return target->unit;
    if (!target->unit)
        return nullptr;
    auto unit = sub_00000001403772D0(target->pSession, target->type, target->id);
    if (!unit)
        target->unit = unit;
    return unit;
}

inline ItemData_14035D020* GetItemData(D2UnitStrc* pItem)
{
    ItemData_14035D020* pData = nullptr;
    if (pItem && pItem->dwUnitType == 4)
        pData = pItem->pItemData;
    return pData;
}

inline bool IsItem(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return false;
    return pUnit->dwUnitType == 4;
}

inline unsigned int GetItemFlags(D2UnitStrc* pItem)
{
    if (IsItem(pItem))
    {
        if (!pItem->pItemData)
            return 0;
        return pItem->pItemData->dwFlags;
    }
    return 0;
}

inline void SetItemFlags(D2UnitStrc* pItem, unsigned int dwFlags)
{
    if (IsItem(pItem) && pItem->pItemData)
        pItem->pItemData->dwFlags = dwFlags;
}

inline void SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, bool bSet)
{
    ItemData_14035D020* pData = GetItemData(pItem);
    if (pData)
    {
        if (bSet)
            pData->dwFlags |= dwFlag;
        else
            pData->dwFlags &= ~dwFlag;
    }
}

// Returns an item's flags and turns on the extra ones it is to be packed with; the caller puts the old ones back.
inline unsigned int AddItemFlags(D2UnitStrc* pItem, unsigned int dwExtra)
{
    const unsigned int dwFlags = GetItemFlags(pItem);
    if (IsItem(pItem) && pItem->pItemData)
        pItem->pItemData->dwFlags |= dwExtra;
    return dwFlags;
}

inline unsigned long long GetBytesUsed(const BitWriter_14032E870* pWriter)
{
    unsigned long long nBytes = pWriter->nBytePos;
    if (pWriter->nBitPos)
        ++nBytes;
    return nBytes;
}

inline void SendPacket(Target_14035EB80* pTarget, const void* pPacket, unsigned long long nSize)
{
    sub_000000014035FA10(pTarget);
    StringRange_14035EB80 tRange = {(const char*)pPacket, (const char*)pPacket + nSize};
    ((IEventSink_14035EB80*)g_0000000141A04A30)->Send(pTarget->nId, &tRange);
}

// Sends an item to a client in its packed form.
// 0x000000014035D020
void sub_000000014035D020(Target_14035EB80* pTarget, D2UnitStrc* pItem, unsigned char nAction, int nUnused, int nFlag)
{
    ItemPacket_14035D020 tPacket;
    D2UnitStrc* pPlayer = Resolve(pTarget);
    D2_ASSERT(pPlayer);
    tPacket.nCommand = 0x9C;
    tPacket.nAction = nAction;
    if (!pItem)
        tPacket.nItemId = -1;
    else
        tPacket.nItemId = pItem->id;
    tPacket.nComponent = sub_0000000140283DD0(pPlayer, pItem);
    const unsigned int dwFlags = AddItemFlags(pItem, 0);
    memset(tPacket.aItem, 0, sizeof(tPacket.aItem));
    Callback_14032E870 tCallback = {g_0000000141731C28};
    BitWriter_14032E870 tWriter;
    tWriter.pData = tPacket.aItem;
    tWriter.nBitCount = sizeof(tPacket.aItem) * 8;
    tWriter.nBytePos = 0;
    tWriter.nBitPos = 0;
    tWriter.nError = 0;
    sub_000000014027C790(pItem, &tWriter, 0, 0, nFlag, &tCallback);
    int nSize;
    if (tWriter.nError)
        nSize = 8;
    else
        nSize = (int)GetBytesUsed(&tWriter) + 8;
    D2_ASSERT((unsigned int)nSize <= sizeof(tPacket));
    tPacket.nSize = (unsigned char)nSize;
    SetItemFlags(pItem, 0);
    SetItemFlag(pItem, dwFlags, true);
    SendPacket(pTarget, &tPacket, tPacket.nSize);
    sub_000000014035CF20((Client*)pTarget, (Unit*)pItem, 0);
}
