// Reports a special item to the client's event sink when the client's own unit picks it up: an identified Stone
// of Jordan, an identified unique whose code is "std" with no unique record, or an identified magic item with the
// Prismatic prefix (only when the flag is clear).
#include "D2Assert.h"


struct D2GameStrc;

struct ItemData_140314330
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
    ItemData_140314330* data;
    char pad18[0x1BD - 0x18];
    unsigned char nVersion;          // 0x1BD
};

struct Target_140313930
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

struct Record_14008A1A0
{
    unsigned short wId;
    char szName[32];
};

struct Record_140215A40
{
    char szName[32];
};

struct StringRange_140314330
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_140314330
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140314330* pData);
};
extern char g_0000000141915830[];   // 0x0000000141915830

D2UnitStrc* sub_000000014032BC80(D2GameStrc* game, int type, int id); // 0x000000014032BC80
Record_14008A1A0* sub_000000014008A1A0(unsigned char nVersion, int nId); // 0x000000014008A1A0
Record_140215A40* sub_0000000140215A40(unsigned char nVersion, int nId); // 0x0000000140215A40
int sub_00000001402275A0(D2UnitStrc* pUnit); // 0x00000001402275A0
void sub_00000001403147B0(Target_140313930* pTarget); // 0x00000001403147B0

__forceinline bool StrEqual_140314330(const char* pLeft, const char* pRight)
{
    while (*pLeft && *pLeft == *pRight)
    {
        ++pLeft;
        ++pRight;
    }
    return *(const unsigned char*)pLeft == *(const unsigned char*)pRight;
}

__forceinline void SendEvent_140314330(Target_140313930* pClient, unsigned char nEvent)
{
    unsigned char aPacket[2];
    aPacket[0] = 0x4A;
    aPacket[1] = nEvent;
    sub_00000001403147B0(pClient);
    StringRange_140314330 tRange = { (const char*)aPacket, (const char*)aPacket + sizeof(aPacket) };
    reinterpret_cast<IEventSink_140314330*>(g_0000000141915830)->Send(pClient->nId, &tRange);
}

inline D2UnitStrc* Resolve_140314330(Target_140313930* target)
{
    D2_ASSERT(target);
    if (target->flags & 1)
        return target->unit;
    if (!target->unit)
        return nullptr;
    D2UnitStrc* unit = sub_000000014032BC80(target->game, target->type, target->id);
    if (!unit)
        target->unit = unit;
    return unit;
}

// 0x0000000140314330
void sub_0000000140314330(Target_140313930* pClient, D2UnitStrc* pUnit, D2UnitStrc* pItem, bool bSkipMagic)
{
    if (!pUnit)
        return;
    if (pUnit != Resolve_140314330(pClient))
        return;
    if (!pItem || pItem->dwUnitType != 4)
        return;
    ItemData_140314330* pData = pItem->data;
    if (!pData || !(pData->dwFlags & 0x10))
        return;

    int nQuality = pData->nQuality;
    unsigned char nVersion = pUnit->nVersion;
    if (nQuality == 7)
    {
        if (pData->nFileIndex != -1)
        {
            Record_14008A1A0* pRecord = sub_000000014008A1A0(nVersion, pData->nFileIndex);
            if (pRecord && StrEqual_140314330(pRecord->szName, "The Stone of Jordan"))
                SendEvent_140314330(pClient, 0x1B);
        }
        else if (sub_00000001402275A0(pItem) == ' dts')
            SendEvent_140314330(pClient, 0x1A);
    }
    else if (nQuality == 4 && !bSkipMagic && pData->wMagicPrefix)
    {
        Record_140215A40* pAffix = sub_0000000140215A40(nVersion, pData->wMagicPrefix);
        if (pAffix && StrEqual_140314330(pAffix->szName, "Prismatic"))
            SendEvent_140314330(pClient, 0x17);
    }
}
