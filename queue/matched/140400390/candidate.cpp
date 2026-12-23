// When the lookup by the owner's type and the given id finds an entry, copies the target's base value to its current value.
#include <cstdint>

struct Record_1400DD730;
Record_1400DD730* sub_00000001400DD730(uint8_t nVersion, int nId);   // 0x00000001400DD730

struct sub_0000000140400390_Owner
{
    char unk0x000[0x106];   // +0x000
    unsigned char nType;    // +0x106
};

struct sub_0000000140400390_Record
{
    int unk0x00;   // +0x00
    int nId;       // +0x04
};

struct sub_0000000140400390_Target
{
    char unk0x000[0x118];   // +0x000
    int nBase;              // +0x118
    int nCurrent;           // +0x11C
};

// 0x0000000140400390
void sub_0000000140400390(sub_0000000140400390_Owner* pOwner, sub_0000000140400390_Record* pRecord, void* pUnused, sub_0000000140400390_Target* pTarget)
{
    if (((void*)sub_00000001400DD730(pOwner->nType, !pRecord ? -1 : pRecord->nId)))
        pTarget->nCurrent = pTarget->nBase;
}
