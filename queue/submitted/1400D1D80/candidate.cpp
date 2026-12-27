struct Unit;
struct Pet_1400D1D80
{
    char pad00[0x48];
    int nUnitId;                            // 0x48
};
Pet_1400D1D80* sub_00000001400D1C50();   // 0x00000001400D1C50
// iblis: differs the pet, seen through the type this unit names
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50
#pragma pack(push, 1)
struct Packet_1400D1D80
{
    unsigned char nId;                      // 0x00
    unsigned char nKind;                    // 0x01
    int nUnitId;                            // 0x02
};
#pragma pack(pop)

inline void SendPacket(Packet_1400D1D80 tPacket)
{
    sub_0000000140120D50(&tPacket, 6);
}

// Sends a request about the unit that 0x1400D1C50 finds.
// 0x00000001400D1D80
void sub_00000001400D1D80()
{
    const Pet_1400D1D80* pPet = sub_00000001400D1C50();
    SendPacket(Packet_1400D1D80{ 0x4F, 7, pPet->nUnitId });
}
