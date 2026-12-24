struct Unit_140333B90
{
    int nUnitType;                      // 0x00
    int nClassId;                       // 0x04
    int nUnitId;                        // 0x08
};

struct Node_140333B90
{
    unsigned int n0;                    // 0x00
    unsigned short n4;                  // 0x04
};

struct Node_1403331D0;
struct D2UnitStrc;
Node_140333B90* sub_00000001403331D0(D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x00000001403331D0

struct Unit_140313930;
void sub_0000000140313930(void* pUnused, Unit_140313930* pUnit, const char* szName);   // 0x0000000140313930

void sub_000000014032D800(void* pGame, void (*pfnCallback)(void*, Unit_140313930*, const char*), const char* pPacket);   // 0x000000014032D800
// iblis: differs the third argument is handed through to the callback; here it is an 11-byte packet

#pragma pack(push, 1)
struct Packet8C_140333750
{
    unsigned char nId;                  // 0x00
    int nFirstId;                       // 0x01
    int nSecondId;                      // 0x05
    unsigned short nValue;              // 0x09
};
#pragma pack(pop)

static __forceinline int GetUnitId(Unit_140333B90* pUnit)
{
    int nUnitId = -1;
    if (!(pUnit)) return nUnitId;
    nUnitId = pUnit->nUnitId;
    return nUnitId;
}

// When the second unit is linked to the first, sends packet 0x8C (both unit ids and the link's value) to every client.
// 0x0000000140333750
void sub_0000000140333750(void* pGame, Unit_140333B90* pFirst, Unit_140333B90* pSecond)
{
    Node_140333B90* pNode = (Node_140333B90*)((Node_1403331D0*)sub_00000001403331D0((D2UnitStrc*)pFirst, (D2UnitStrc*)pSecond));
    if (pNode) {
        unsigned short nValue = pNode->n4;
        int nSecondId = GetUnitId(pSecond);
        auto local1 = GetUnitId(pFirst);
        int nFirstId = local1;
        Packet8C_140333750 tPacket;
        tPacket.nId = 0x8C;
        tPacket.nFirstId = nFirstId;
        tPacket.nSecondId = nSecondId;
        tPacket.nValue = nValue;
        sub_000000014032D800(pGame, sub_0000000140313930, (const char*)&tPacket);
    } return;
}
