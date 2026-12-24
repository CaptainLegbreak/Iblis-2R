#include "D2Assert.h"
#include <string.h>

struct D2GameStrc;

struct ItemData_140311DD0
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
    ItemData_140311DD0* pItemData;   // 0x10
};

struct Target_140313930
{
    int nId;                         // 0x000
    char pad4[0x268];
    int type;                        // 0x29C
    int id;                          // 0x2A0
    char pad2A4[4];
    D2UnitStrc* unit;                // 0x2A8
    char pad2B0[0x30];
    D2GameStrc* pSession;            // 0x2E0
    char pad2E8[0x228];
    unsigned flags;                  // 0x510
};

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
    virtual void Send(int nTarget, StringRange_140313930* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct BitWriter_1402E55D0
{
    void* pData;                     // 0x00
    long long nBitCount;    // 0x08
    long long nBytePos;     // 0x10
    long long nBitPos;      // 0x18
    int nError;                      // 0x20
};

extern void* g_00000001416455D0[];   // 0x00000001416455D0
struct Callback_1402E55D0
{
    void** pVtbl;
};

#pragma pack(push, 1)
struct ItemPacket_140311DD0
{
    unsigned char nCommand;          // 0x00
    unsigned char nAction;           // 0x01
    unsigned char nSize;             // 0x02
    unsigned char nComponent;        // 0x03
    int nItemId;                     // 0x04
    unsigned char aItem[0xF4];       // 0x08
};
#pragma pack(pop)

D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nId);   // 0x000000014032BC80
unsigned char sub_000000014023CE30(D2UnitStrc* pPlayer, D2UnitStrc* pItem);   // 0x000000014023CE30
int sub_00000001402359F0(D2UnitStrc* pItem, BitWriter_1402E55D0* pWriter, int nA, int nB, int nC, Callback_1402E55D0* pCallback);   // 0x00000001402359F0
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0
struct Client;
struct Unit;
int sub_0000000140311CD0(Client* client, Unit* item, int flags);   // 0x0000000140311CD0

inline D2UnitStrc* Resolve(Target_140313930* target)
{
    D2_ASSERT(target);
    if (target->flags & 1)
        return target->unit;
    if (!target->unit)
        return nullptr;
    auto unit = sub_000000014032BC80(target->pSession, target->type, target->id);
    if (!unit)
        target->unit = unit;
    return unit;
}

inline ItemData_140311DD0* GetItemData(D2UnitStrc* pItem)
{
    ItemData_140311DD0* pData = nullptr;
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
    ItemData_140311DD0* pData = GetItemData(pItem);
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

inline unsigned long long GetBytesUsed(const BitWriter_1402E55D0* pWriter)
{
    unsigned long long nBytes = pWriter->nBytePos;
    if (pWriter->nBitPos)
        ++nBytes;
    return nBytes;
}

inline void SendPacket(Target_140313930* pTarget, const void* pPacket, unsigned long long nSize)
{
    sub_00000001403147B0(pTarget);
    StringRange_140313930 tRange = {(const char*)pPacket, (const char*)pPacket + nSize};
    ((IEventSink_140313930*)g_0000000141915830)->Send(pTarget->nId, &tRange);
}

// Sends an item to a client in its packed form.
// 0x0000000140311DD0
void sub_0000000140311DD0(Target_140313930* pTarget, D2UnitStrc* pItem, unsigned char nAction, int nUnused, int nFlag)
{
    ItemPacket_140311DD0 tPacket;
    D2UnitStrc* pPlayer = Resolve(pTarget);
    D2_ASSERT(pPlayer);
    tPacket.nCommand = 0x9C;
    tPacket.nAction = nAction;
    if (!pItem)
        tPacket.nItemId = -1;
    else
        tPacket.nItemId = pItem->id;
    tPacket.nComponent = sub_000000014023CE30(pPlayer, pItem);
    const unsigned int dwFlags = AddItemFlags(pItem, 0);
    memset(tPacket.aItem, 0, sizeof(tPacket.aItem));
    Callback_1402E55D0 tCallback = {g_00000001416455D0};
    BitWriter_1402E55D0 tWriter;
    tWriter.pData = tPacket.aItem;
    tWriter.nBitCount = sizeof(tPacket.aItem) * 8;
    tWriter.nBytePos = 0;
    tWriter.nBitPos = 0;
    tWriter.nError = 0;
    sub_00000001402359F0(pItem, &tWriter, 0, 0, nFlag, &tCallback);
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
    sub_0000000140311CD0((Client*)pTarget, (Unit*)pItem, 0);
}
