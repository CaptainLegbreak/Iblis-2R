// Sets the byte flag 0x142A233DD to the given value when it is clear, else clears it.

extern unsigned char g_0000000142A233DD;   // 0x0000000142A233DD

// 0x00000001401253E0
void sub_00000001401253E0(unsigned char nValue)
{
    g_0000000142A233DD = g_0000000142A233DD ? 0 : nValue;
}
