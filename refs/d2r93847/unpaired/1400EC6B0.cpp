// Sends a 3-byte message (a byte, then a short) through the call D2RLoader redirected to D2RCore.

#pragma pack(push, 1)
struct sub_00000001400EC6B0_Message
{
    unsigned char nType;                             // +0x00
    unsigned short nValue;                           // +0x01
};
#pragma pack(pop)

// D2RLoader redirected this call to D2RCore (0x143E2B73C); the original callee is unknown, so it has no marker.
void sub_0000000143E2B73C_Unknown(void* pMessage, int nSize);

// 0x00000001400EC6B0
void sub_00000001400EC6B0(unsigned char nType, unsigned short nValue)
{
    sub_00000001400EC6B0_Message tMessage;
    tMessage.nType = nType;
    tMessage.nValue = nValue;
    sub_0000000143E2B73C_Unknown(&tMessage, 3);
}
