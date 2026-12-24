// Runs the unit action of a packed request on the unit it names.
struct Unit;
Unit* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470
void sub_00000001400A7280(Unit* pUnit);   // 0x00000001400A7280

#pragma pack(push, 1)
struct Request_1400E2A80
{
    unsigned char nType;                    // 0x00
    unsigned char nUnitType;                // 0x01
    unsigned char n02;                      // 0x02
    int nUnitId;                            // 0x03
    unsigned short n07;                    // 0x07
};
#pragma pack(pop)

// 0x00000001400E2A80
void sub_00000001400E2A80(const Request_1400E2A80* pRequest)
{
    Request_1400E2A80 tRequest = *pRequest;
    Unit* pUnit = sub_0000000140067470(tRequest.nUnitId, tRequest.nUnitType);
    if (pUnit)
        sub_00000001400A7280(pUnit);
}
