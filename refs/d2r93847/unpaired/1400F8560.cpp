// The setting 0x142A457EC when it is above 8 and 0x140A197A0 accepts the object 0x140A19730 returns, else 9.
// Written from the disassembly (sibling of 0x1400F8530).

extern int g_0000000142A457EC;   // 0x0000000142A457EC
void* sub_0000000140A19730();   // 0x0000000140A19730
bool sub_0000000140A197A0(void* pObject);   // 0x0000000140A197A0

// 0x00000001400F8560
int sub_00000001400F8560()
{
    if (g_0000000142A457EC > 8 && sub_0000000140A197A0(sub_0000000140A19730()))
    {
        return g_0000000142A457EC;
    }

    return 9;
}
