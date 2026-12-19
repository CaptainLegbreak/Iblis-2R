// Reports a special item to the client's event sink when the client's own unit picks it up: an identified Stone
// of Jordan, an identified unique whose code is "std" with no unique record, or an identified magic item with the
// Prismatic prefix (only when the flag is clear).
#include "D2Assert.h"


struct D2GameStrc;

struct ItemData_14035F590
{
    int nQuality;
    char pad4[0x14];
    unsigned int dwFlags;            // 0x18
    char pad1C[0x18];
    int nFileIndex;                  // 0x34
    char pad38[0x10];
    unsigned short wMagicPrefix;     // 0x48
};

struct D2UnitStrc
{
    int dwUnitType;
    unsigned dwClassId;
    int dwUnitId;
    int mode;
    ItemData_14035F590* data;
    char pad18[0x1BD - 0x18];
    unsigned char nVersion;          // 0x1BD
};

struct Target_14035EB80
{
    int nId;
    char pad4[0x298];
    int type, id;
    char pad2A4[4];
    D2UnitStrc* unit;
    char pad2B0[0x30];
    D2GameStrc* game;
    char pad2E8[0x228];
    unsigned flags;
};

struct Record_14009A910
{
    unsigned short wId;
    char szName[32];
};

struct Record_14025C940
{
    char szName[32];
};

struct StringRange_14035F590
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_14035F590
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035F590* pData);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

D2UnitStrc* sub_00000001403772D0(D2GameStrc* game, int type, int id); // 0x00000001403772D0
Record_14009A910* sub_000000014009A910(unsigned char nVersion, int nId); // 0x000000014009A910
Record_14025C940* sub_000000014025C940(unsigned char nVersion, int nId); // 0x000000014025C940
int sub_000000014026E470(D2UnitStrc* pUnit); // 0x000000014026E470
void sub_000000014035FA10(Target_14035EB80* pTarget); // 0x000000014035FA10

__forceinline bool StrEqual_14035F590(const char* pLeft, const char* pRight)
{
    while (*pLeft && *pLeft == *pRight)
    {
        ++pLeft;
        ++pRight;
    }
    return *(const unsigned char*)pLeft == *(const unsigned char*)pRight;
}

__forceinline void SendEvent_14035F590(Target_14035EB80* pClient, unsigned char nEvent)
{
    unsigned char aPacket[2];
    aPacket[0] = 0x4A;
    aPacket[1] = nEvent;
    sub_000000014035FA10(pClient);
    StringRange_14035F590 tRange = { (const char*)aPacket, (const char*)aPacket + sizeof(aPacket) };
    reinterpret_cast<IEventSink_14035F590*>(g_0000000141A04A30)->Send(pClient->nId, &tRange);
}

inline D2UnitStrc* Resolve_14035F590(Target_14035EB80* target)
{
    D2_ASSERT(target);
    if (target->flags & 1)
        return target->unit;
    if (!target->unit)
        return nullptr;
    D2UnitStrc* unit = sub_00000001403772D0(target->game, target->type, target->id);
    if (!unit)
        target->unit = unit;
    return unit;
}

// 0x000000014035F590
void sub_000000014035F590(Target_14035EB80* pClient, D2UnitStrc* pUnit, D2UnitStrc* pItem, bool bSkipMagic)
{
    if (!pUnit)
        return;
    if (pUnit != Resolve_14035F590(pClient))
        return;
    if (!pItem || pItem->dwUnitType != 4)
        return;
    ItemData_14035F590* pData = pItem->data;
    if (!pData || !(pData->dwFlags & 0x10))
        return;

    int nQuality = pData->nQuality;
    unsigned char nVersion = pUnit->nVersion;
    if (nQuality == 7)
    {
        if (pData->nFileIndex != -1)
        {
            Record_14009A910* pRecord = sub_000000014009A910(nVersion, pData->nFileIndex);
            if (pRecord && StrEqual_14035F590(pRecord->szName, "The Stone of Jordan"))
                SendEvent_14035F590(pClient, 0x1B);
        }
        else if (sub_000000014026E470(pItem) == ' dts')
            SendEvent_14035F590(pClient, 0x1A);
    }
    else if (nQuality == 4 && !bSkipMagic && pData->wMagicPrefix)
    {
        Record_14025C940* pAffix = sub_000000014025C940(nVersion, pData->wMagicPrefix);
        if (pAffix && StrEqual_14035F590(pAffix->szName, "Prismatic"))
            SendEvent_14035F590(pClient, 0x17);
    }
}
