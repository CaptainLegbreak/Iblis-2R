// argument 5 of SKILLS_AssignSkill (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
// Unpacks a packed message, finds the unit it names and applies the change to it.
#pragma pack(push, 1)
struct sub_00000001400E1240_Message
{
    unsigned char bType;     // +0x00
    unsigned char bKind;     // +0x01
    unsigned char bMode;     // +0x02
    int nUnit;               // +0x03
    unsigned short wValue;   // +0x07
    unsigned char bFlag;     // +0x09
};
#pragma pack(pop)

// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
void* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline void* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
// iblis: differs this unit's own view of the types; same registers and sizes
void SKILLS_AssignSkill(void* pUnit, int nValue, unsigned char bFlag, unsigned char bMode, int nDropped);   // 0x0000000140248F70

// 0x00000001400E1240
void sub_00000001400E1240(const sub_00000001400E1240_Message* pMessage)
{
    int nValue = pMessage->wValue;
    void* pUnit = CLIENT_FindUnit(pMessage->nUnit, pMessage->bKind);
    if (pUnit)
        SKILLS_AssignSkill(pUnit, nValue, pMessage->bFlag, pMessage->bMode, 0);
}
