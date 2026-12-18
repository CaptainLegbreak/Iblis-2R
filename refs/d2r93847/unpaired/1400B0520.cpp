bool sub_0000000140180A70();   // 0x0000000140180A70
extern unsigned char g_0000000142A26AD8;   // 0x0000000142A26AD8

// 0x00000001400B0520
unsigned char sub_00000001400B0520()
{
    const bool bEnabled = sub_0000000140180A70();
    unsigned char nValue = g_0000000142A26AD8;
    if (!bEnabled)
    {
        nValue = 0;
    }

    return nValue;
}
