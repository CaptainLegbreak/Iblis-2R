// Releases the global object (if any) and clears it together with its count; always succeeds.
void sub_0000000140ADDDF0(void* pObject);   // 0x0000000140ADDDF0
struct Root_140ADC960;
extern Root_140ADC960* g_0000000141DEB098;   // 0x0000000141DEB098
extern int g_0000000141DEB0A0;   // 0x0000000141DEB0A0

// 0x0000000140ADDC90
bool sub_0000000140ADDC90()
{
    if (g_0000000141DEB098)
        sub_0000000140ADDDF0(g_0000000141DEB098);
    g_0000000141DEB098 = nullptr;
    g_0000000141DEB0A0 = 0;
    return true;
}
