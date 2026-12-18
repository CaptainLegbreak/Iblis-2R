// Looks up the "SettingsPanel" widget into 0x142A98BC8, then runs 0x14024D9E0 with 0.

void* sub_0000000140846170(const char* szName);   // 0x0000000140846170
void sub_000000014024D9E0(int nValue);   // 0x000000014024D9E0
extern void* g_0000000142A98BC8;   // 0x0000000142A98BC8

// 0x000000014024B320
void sub_000000014024B320()
{
    g_0000000142A98BC8 = sub_0000000140846170("SettingsPanel");
    sub_000000014024D9E0(0);
}
