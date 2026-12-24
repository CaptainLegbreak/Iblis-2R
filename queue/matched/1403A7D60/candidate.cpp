// When the lookup by the owner's type and the given id finds an entry, copies the target's base value to its current value.
#include <cstdint>

struct Record_1400C5F30;
Record_1400C5F30* sub_00000001400C5F30(uint8_t nVersion, int nId);   // 0x00000001400C5F30

struct sub_00000001403A7D60_Owner
{
    char unk0x000[0x106];   // +0x000
    unsigned char nType;    // +0x106
};

struct sub_00000001403A7D60_Record
{
    int unk0x00;   // +0x00
    int nId;       // +0x04
};

struct sub_00000001403A7D60_Target
{
    char unk0x000[0x118];   // +0x000
    int nBase;              // +0x118
    int nCurrent;           // +0x11C
};

// 0x00000001403A7D60
void sub_00000001403A7D60(sub_00000001403A7D60_Owner* pOwner, sub_00000001403A7D60_Record* pRecord, void* pUnused, sub_00000001403A7D60_Target* pTarget)
{
    if (((void*)sub_00000001400C5F30(pOwner->nType, !pRecord ? -1 : pRecord->nId)))
        pTarget->nCurrent = pTarget->nBase;
}
