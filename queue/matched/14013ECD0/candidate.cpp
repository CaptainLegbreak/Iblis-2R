#pragma pack(push, 1)
struct Packet_14013ECD0
{
    unsigned char nId;                      // 0x00
    int nStep;                              // 0x01
    int nNpcId;                             // 0x05
    int nOtherId;                           // 0x09
    int nParamA;                            // 0x0D
    int nParamB;                            // 0x11
    int nParamC;                            // 0x15
};
#pragma pack(pop)
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50
struct Unit
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                           // 0x08
};
inline int GetUnitId_14013ECD0(const Unit* pUnit) { return !pUnit ? -1 : pUnit->id; }
unsigned char sub_000000014013E820(unsigned int nClassId);   // 0x000000014013E820
void sub_00000001401A7A50(unsigned char nKind);   // 0x00000001401A7A50

inline void SendNpc_14013ECD0(int nStep, int nNpcId, int nOtherId, int nParamA, int nParamB, int nParamC)
{
    Packet_14013ECD0 tPacket;
    tPacket.nId = 0x63;
    tPacket.nStep = nStep;
    tPacket.nNpcId = nNpcId;
    tPacket.nOtherId = nOtherId;
    tPacket.nParamA = nParamA;
    tPacket.nParamB = nParamB;
    tPacket.nParamC = nParamC;
    sub_0000000140120D50(&tPacket, sizeof(tPacket));
}

// Tells the interface about the first unit, then sends step 0 of message 0x63 about both.
// 0x000000014013ECD0
void sub_000000014013ECD0(const Unit* pNpc, const Unit* pOther)
{
    sub_00000001401A7A50(sub_000000014013E820(!pNpc ? -1 : pNpc->dwClassId));
    SendNpc_14013ECD0(0, GetUnitId_14013ECD0(pNpc), GetUnitId_14013ECD0(pOther), 0, 0, 0);
}
