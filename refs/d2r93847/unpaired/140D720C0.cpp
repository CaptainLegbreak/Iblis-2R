// D2R-only: a "true"/"false" setting handler: stores 4 when the value reads "true", else 0. Written from the
// disassembly.

struct Unk_140D720C0_Value
{
    const char* szValue;   // +0x00
};

extern int g_00000001434F38FC;   // 0x00000001434F38FC

int sub_00000001412277D0(const char* szString1, const char* szString2);   // 0x00000001412277D0

// 0x0000000140D720C0
void sub_0000000140D720C0(const Unk_140D720C0_Value* pValue)
{
    g_00000001434F38FC = sub_00000001412277D0(pValue->szValue, "true") == 0 ? 4 : 0;
}
