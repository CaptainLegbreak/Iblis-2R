// Runs the unit action of a packed request on the unit it names.
struct Unit;
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void sub_00000001400BE470(Unit* pUnit);   // 0x00000001400BE470

#pragma pack(push, 1)
struct Request_1400FEBA0
{
    unsigned char nType;                    // 0x00
    unsigned char nUnitType;                // 0x01
    unsigned char n02;                      // 0x02
    int nUnitId;                            // 0x03
    unsigned short n07;                    // 0x07
};
#pragma pack(pop)

// 0x00000001400FEBA0
void sub_00000001400FEBA0(const Request_1400FEBA0* pRequest)
{
    Request_1400FEBA0 tRequest = *pRequest;
    Unit* pUnit = sub_000000014006DD30(tRequest.nUnitId, tRequest.nUnitType);
    if (pUnit)
        sub_00000001400BE470(pUnit);
}
