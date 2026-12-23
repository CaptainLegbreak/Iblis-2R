struct Unit_14037F410
{
    int nUnitType;                      // 0x00
    int nClassId;                       // 0x04
    int nUnitId;                        // 0x08
};

struct Node_14037F410
{
    unsigned int n0;                    // 0x00
    unsigned short n4;                  // 0x04
};

struct Node_14037EA50;
struct D2UnitStrc;
Node_14037F410* sub_000000014037EA50(D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x000000014037EA50

struct Unit_14035EB80;
void sub_000000014035EB80(void* pUnused, Unit_14035EB80* pUnit, const char* szName);   // 0x000000014035EB80

void sub_0000000140378EF0(void* pGame, void (*pfnCallback)(void*, Unit_14035EB80*, const char*), const char* pPacket);   // 0x0000000140378EF0
// iblis: differs the third argument is handed through to the callback; here it is an 11-byte packet

#pragma pack(push, 1)
struct Packet8C_14037EFD0
{
    unsigned char nId;                  // 0x00
    int nFirstId;                       // 0x01
    int nSecondId;                      // 0x05
    unsigned short nValue;              // 0x09
};
#pragma pack(pop)

static __forceinline int GetUnitId(Unit_14037F410* pUnit)
{
    int nUnitId = -1;
    if (!(pUnit)) return nUnitId;
    nUnitId = pUnit->nUnitId;
    return nUnitId;
}

// When the second unit is linked to the first, sends packet 0x8C (both unit ids and the link's value) to every client.
// 0x000000014037EFD0
void sub_000000014037EFD0(void* pGame, Unit_14037F410* pFirst, Unit_14037F410* pSecond)
{
    Node_14037F410* pNode = (Node_14037F410*)((Node_14037EA50*)sub_000000014037EA50((D2UnitStrc*)pFirst, (D2UnitStrc*)pSecond));
    if (pNode) {
        unsigned short nValue = pNode->n4;
        int nSecondId = GetUnitId(pSecond);
        auto local1 = GetUnitId(pFirst);
        int nFirstId = local1;
        Packet8C_14037EFD0 tPacket;
        tPacket.nId = 0x8C;
        tPacket.nFirstId = nFirstId;
        tPacket.nSecondId = nSecondId;
        tPacket.nValue = nValue;
        sub_0000000140378EF0(pGame, sub_000000014035EB80, (const char*)&tPacket);
    } return;
}
