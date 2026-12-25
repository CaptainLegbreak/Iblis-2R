#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Kind_1400DB810
{
    unsigned char pad00[0x29];
    unsigned char nFlags;                // 0x29
};
struct Holder_1400DB810
{
    unsigned char pad00[0x18];
    Kind_1400DB810** ppKind;             // 0x18
};
struct SlotFlag_0000000141D22FE1 { bool value; char unknown[15]; };
extern SlotFlag_0000000141D22FE1 g_0000000141D22FE1[];   // 0x0000000141D22FE1
extern unsigned int g_0000000141C79000[8];   // 0x0000000141C79000

struct Owner_1400DB810
{
    int nType;                           // 0x00
    int n04;                             // 0x04
    unsigned int nId;                    // 0x08
    unsigned char pad0C[0x100 - 0x0C];
    Holder_1400DB810* pHolder;           // 0x100
    unsigned char pad108[0x1BD - 0x108];
    uint8_t nVersion;                    // 0x1BD
};

struct Record_1400DB810
{
    unsigned char pad00[0x34];
    unsigned char nMode;                 // 0x34
};

struct Object_1400DB810
{
    unsigned int nFlags;                 // 0x00
    unsigned char pad04[0x08 - 0x04];
    Owner_1400DB810* pOwner;             // 0x08
    void* p10;                           // 0x10
    unsigned char pad18[0x28 - 0x18];
    short** ppValue;                     // 0x28
};

struct Resource_1400F39F0;
struct Record_1401B7560;
int sub_00000001400DB6B0(Resource_1400F39F0* pObject);   // 0x00000001400DB6B0
int sub_000000014006C480(void* pOwner);   // 0x000000014006C480
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nValue);   // 0x0000000140067390
void sub_00000001400DB0E0(Resource_1400F39F0* pObject);   // 0x00000001400DB0E0

// The player's place among the eight, or -1.
inline unsigned int GetPlayerIndex(const Owner_1400DB810* pUnit)
{
    if (pUnit && pUnit->nType == 0)
    {
        for (unsigned int i = 0; i < 8; ++i) if (g_0000000141C79000[i] == pUnit->nId) return i;
    }
    return -1;
}
inline Kind_1400DB810** GetKind(const Holder_1400DB810* pHolder)
{
    if (!pHolder)
        return nullptr;
    return pHolder->ppKind;
}

// 0x00000001400DB810
int sub_00000001400DB810(Object_1400DB810* pObject, short** ppValue)
{
    D2_ASSERT(pObject->pOwner);
    Holder_1400DB810* pHolder = pObject->pOwner->pHolder;
    Kind_1400DB810** ppKind = GetKind(pHolder);
    if (pObject->p10 && ppKind && ((*ppKind)->nFlags & 8))
        g_0000000141D22FE1[(unsigned int)GetPlayerIndex(pObject->pOwner)].value = false;
    if (sub_00000001400DB6B0((Resource_1400F39F0*)pObject))
    {
        pObject->ppValue = ppValue;
        if (sub_000000014006C480(pObject->pOwner))
        {
            Record_1400DB810* pRecord = (Record_1400DB810*)sub_0000000140067390(!pObject->pOwner ? (uint8_t)0 : pObject->pOwner->nVersion, !pObject->ppValue ? 0 : **pObject->ppValue);
            if (pRecord->nMode == 1 && !(pObject->nFlags & 0x40))
                pObject->nFlags |= 0x80;
            sub_00000001400DB0E0((Resource_1400F39F0*)pObject);
        }
    }
    return 1;
}
