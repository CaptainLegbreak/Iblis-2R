// Returns the client globals block (0x142A210A0).

struct D2ClientGlobalsStrc
{
    char _unk0x00[0x08];
};

extern D2ClientGlobalsStrc g_0000000142A210A0;   // 0x0000000142A210A0

// 0x0000000140076010
D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals()
{
    return &g_0000000142A210A0;
}
