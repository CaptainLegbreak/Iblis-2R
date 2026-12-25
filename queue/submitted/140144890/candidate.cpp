// Calls sub_0000000140144410, then sends message 0x39 with the global at 0x141DEBCEC, and reports success.
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC

bool sub_0000000140144410(void* pUnused);   // 0x0000000140144410
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50

#pragma pack(push, 1)
struct Packet_140144890
{
    unsigned char nType;                    // 0x00
    int nValue;                             // 0x01
};
#pragma pack(pop)

static inline void SendPacket_140144890(unsigned char nType, int nValue)
{
    Packet_140144890 tPacket;
    tPacket.nType = nType;
    tPacket.nValue = nValue;
    sub_0000000140120D50(&tPacket, sizeof(tPacket));
}

// 0x0000000140144890
bool sub_0000000140144890(void* pUnused)
{
    sub_0000000140144410(pUnused);
    SendPacket_140144890(0x39, g_0000000141DEBCEC);
    return true;
}
