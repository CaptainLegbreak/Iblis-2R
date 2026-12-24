#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Kind_1400F3560
{
    unsigned char pad00[0x29];
    unsigned char nFlags;                // 0x29
};
struct Holder_1400F3560
{
    unsigned char pad00[0x18];
    Kind_1400F3560** ppKind;             // 0x18
};
struct SlotFlag_0000000141E12221 { bool value; char unknown[15]; };
extern SlotFlag_0000000141E12221 g_0000000141E12221[];   // 0x0000000141E12221
int sub_00000001400744E0(void* pHandle);   // 0x00000001400744E0

struct Owner_1400F3560
{
    unsigned char pad00[0x100];
    Holder_1400F3560* pHolder;           // 0x100
    unsigned char pad108[0x1BD - 0x108];
    uint8_t nVersion;                    // 0x1BD
};

struct Record_1400F3560
{
    unsigned char pad00[0x34];
    unsigned char nMode;                 // 0x34
};

struct Object_1400F3560
{
    unsigned int nFlags;                 // 0x00
    unsigned char pad04[0x08 - 0x04];
    Owner_1400F3560* pOwner;             // 0x08
    void* p10;                           // 0x10
    unsigned char pad18[0x28 - 0x18];
    short** ppValue;                     // 0x28
};

struct Resource_1400F39F0;
struct Record_1401B7560;
int sub_00000001400F3400(Resource_1400F39F0* pObject);   // 0x00000001400F3400
int sub_0000000140075F80(void* pOwner);   // 0x0000000140075F80
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nValue);   // 0x000000014006CD90
void sub_00000001400F2E50(Resource_1400F39F0* pObject);   // 0x00000001400F2E50

inline Kind_1400F3560** GetKind(const Holder_1400F3560* pHolder)
{
    if (!pHolder)
        return nullptr;
    return pHolder->ppKind;
}

// 0x00000001400F3560
int sub_00000001400F3560(Object_1400F3560* pObject, short** ppValue)
{
    D2_ASSERT(pObject->pOwner);
    Holder_1400F3560* pHolder = pObject->pOwner->pHolder;
    Kind_1400F3560** ppKind = GetKind(pHolder);
    if (pObject->p10 && ppKind && ((*ppKind)->nFlags & 8))
        g_0000000141E12221[(unsigned int)sub_00000001400744E0(pObject->pOwner)].value = false;
    if (sub_00000001400F3400((Resource_1400F39F0*)pObject))
    {
        pObject->ppValue = ppValue;
        if (sub_0000000140075F80(pObject->pOwner))
        {
            Record_1400F3560* pRecord = (Record_1400F3560*)sub_000000014006CD90(!pObject->pOwner ? (uint8_t)0 : pObject->pOwner->nVersion, !pObject->ppValue ? 0 : **pObject->ppValue);
            if (pRecord->nMode == 1 && !(pObject->nFlags & 0x40))
                pObject->nFlags |= 0x80;
            sub_00000001400F2E50((Resource_1400F39F0*)pObject);
        }
    }
    return 1;
}
