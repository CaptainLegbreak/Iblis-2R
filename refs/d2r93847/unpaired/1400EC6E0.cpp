// Sends a 5-byte message (a byte, then an int) through the call D2RLoader redirected to D2RCore.

#pragma pack(push, 1)
struct sub_00000001400EC6E0_Message
{
    unsigned char nType;                             // +0x00
    int nValue;                                      // +0x01
};
#pragma pack(pop)

// D2RLoader redirected this call to D2RCore (0x143E2B73C); the original callee is unknown, so it has no marker.
void sub_0000000143E2B73C_Unknown(sub_00000001400EC6E0_Message* pMessage, int nSize);

// 0x00000001400EC6E0
void sub_00000001400EC6E0(unsigned char nType, int nValue)
{
    sub_00000001400EC6E0_Message tMessage;
    tMessage.nType = nType;
    tMessage.nValue = nValue;
    sub_0000000143E2B73C_Unknown(&tMessage, 5);
}
