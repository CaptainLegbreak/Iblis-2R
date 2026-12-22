#include "D2Assert.h"
#include <string.h>

struct D2GameStrc;

struct ItemData_14035D2B0
{
    unsigned char aUnk00[0x18];
    unsigned int dwFlags;            // 0x18
    unsigned char aUnk1C[0x38];
    unsigned char nUnk54;            // 0x54
    int nUnk58;                      // 0x58
};

struct D2UnitStrc
{
    int dwUnitType;                  // 0x00
    int dwClassId;                   // 0x04
    int id;                          // 0x08
    int dwMode;                      // 0x0C
    ItemData_14035D2B0* pItemData;   // 0x10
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
struct OwnedItemPacket_14035D2B0
{
    unsigned char nCommand;          // 0x00
    unsigned char nAction;           // 0x01
    unsigned char nSize;             // 0x02
    unsigned char nComponent;        // 0x03
    int nItemId;                     // 0x04
    unsigned char nOwnerType;        // 0x08
    int nOwnerId;                    // 0x09
    unsigned char aItem[0xF4];       // 0x0D
};
#pragma pack(pop)

unsigned char sub_0000000140283DD0(D2UnitStrc* pPlayer, D2UnitStrc* pItem);   // 0x0000000140283DD0
int sub_000000014027C790(D2UnitStrc* pItem, BitWriter_14032E870* pWriter, int nA, int nB, int nC, Callback_14032E870* pCallback);   // 0x000000014027C790
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
int sub_000000014035CF20(Target_14035EB80* pTarget, D2UnitStrc* pItem, int nFlags);   // 0x000000014035CF20

inline ItemData_14035D2B0* GetItemData(D2UnitStrc* pItem)
{
    ItemData_14035D2B0* pData = nullptr;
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
    ItemData_14035D2B0* pData = GetItemData(pItem); if (pData) return pData->dwFlags; return 0;
}

inline void SetItemFlags(D2UnitStrc* pItem, unsigned int dwFlags)
{
    if (IsItem(pItem)) if (pItem->pItemData) pItem->pItemData->dwFlags = dwFlags;
}

inline void SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, bool bSet)
{
    ItemData_14035D2B0* pData = GetItemData(pItem);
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
    { ItemData_14035D2B0* pData = GetItemData(pItem); if (pData) pData->dwFlags |= dwExtra; }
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

inline unsigned char GetItem54(D2UnitStrc* pItem)
{
    if (IsItem(pItem)) { if (!pItem->pItemData) return 0; return pItem->pItemData->nUnk54; } return 0;
}

inline int GetItem58(D2UnitStrc* pItem)
{
    if (IsItem(pItem)) if (pItem->pItemData) return pItem->pItemData->nUnk58; return 0;
}

inline void SetItem54(D2UnitStrc* pItem, unsigned char nValue)
{
    if (IsItem(pItem)) if (pItem->pItemData) pItem->pItemData->nUnk54 = nValue;
}

inline int GetId(const D2UnitStrc* pUnit)
{
    if (!pUnit) return -1; return pUnit->id;
}

inline int GetType(const D2UnitStrc* pUnit)
{
    if (!pUnit) return 6; return pUnit->dwUnitType;
}

inline bool IsPending(D2UnitStrc* pItem, int& n) { n = 0; if (IsItem(pItem) && pItem->pItemData) { if (pItem->pItemData->nUnk54) return false; n = pItem->pItemData->nUnk58; } return true; }
inline bool IsPending2(D2UnitStrc* pItem) { if (IsItem(pItem) && pItem->pItemData) { if (pItem->pItemData->nUnk54) return false; } return true; }
inline int GetPending(D2UnitStrc* pItem) { if (IsItem(pItem) && pItem->pItemData && !pItem->pItemData->nUnk54) return pItem->pItemData->nUnk58; return 0; }
inline bool IsPending3(D2UnitStrc* pItem, int* n) { *n = 0; if (IsItem(pItem) && pItem->pItemData) { if (pItem->pItemData->nUnk54) return false; *n = pItem->pItemData->nUnk58; } return true; }
inline int SetItem54R(D2UnitStrc* pItem, int n) { SetItem54(pItem, (unsigned char)n); return n; }
inline void Set54N(D2UnitStrc* p, int n) { if (IsItem(p) && p->pItemData) p->pItemData->nUnk54 = (unsigned char)n; }
inline int GetItem58b(D2UnitStrc* p) { ItemData_14035D2B0* d = GetItemData(p); return d ? d->nUnk58 : 0; }
inline int Move58(D2UnitStrc* p) { int n = GetItem58b(p); if (IsItem(p) && p->pItemData) p->pItemData->nUnk54 = (unsigned char)n; return n; }
inline int Move58b(D2UnitStrc* p) { if (!IsPending2(p)) return 0; int n = GetItem58(p); if (IsItem(p) && p->pItemData) p->pItemData->nUnk54 = (unsigned char)n; return n; }
// Sends an item that belongs to a unit to a client in its packed form.
// 0x000000014035D2B0
void sub_000000014035D2B0(Target_14035EB80* pTarget, D2UnitStrc* pOwner, D2UnitStrc* pItem, unsigned char nAction, int nFlags,
                          int nUnused)
{
    OwnedItemPacket_14035D2B0 tPacket;
    tPacket.nCommand = 0x9D;
    tPacket.nAction = nAction;
    tPacket.nComponent = sub_0000000140283DD0(pOwner, pItem);
    int nItemId = -1; int nOwnerId = nItemId;
    if (pItem != nullptr) { nItemId = pItem->id; } tPacket.nItemId = nItemId;
    if (!pOwner) tPacket.nOwnerType = 6; else { tPacket.nOwnerType = (unsigned char)GetType(pOwner); nOwnerId = pOwner->id; } tPacket.nOwnerId = nOwnerId;
    const unsigned int dwOldFlags = AddItemFlags(pItem, nFlags);
    int nValue = 0;
    if (IsPending2(pItem))
    {
        nValue = GetItem58(pItem);
        SetItem54(pItem, (unsigned char)nValue);
    }
    Callback_14032E870 tCallback = {g_0000000141731C28};
    BitWriter_14032E870 tWriter;
    tWriter.pData = tPacket.aItem;
    tWriter.nBitCount = sizeof(tPacket.aItem) * 8;
    tWriter.nBytePos = 0;
    tWriter.nBitPos = 0;
    tWriter.nError = 0;
    sub_000000014027C790(pItem, &tWriter, 0, 0, 0, &tCallback);
    int nSize;
    if (tWriter.nError)
        nSize = 0xD;
    else
        nSize = (int)GetBytesUsed(&tWriter) + 0xD;
    D2_ASSERT((unsigned int)nSize <= 0xFC);
    if (pItem)
    {
        if (nValue)
            SetItem54(pItem, 0);
        SetItemFlags(pItem, 0);
        SetItemFlag(pItem, dwOldFlags, true);
    }
    tPacket.nSize = (unsigned char)nSize;
    if (pTarget)
        SendPacket(pTarget, &tPacket, (unsigned char)nSize);
    sub_000000014035CF20(pTarget, pItem, nFlags);
}
