// Dynamic initializer (stands for the compiler's ??__E symbol): adds the setting group 0x140172F00 returns to the
// registry 0x140D2E560 gives (0x1400DB9F0 takes it by reference and returns the stored entry) and keeps the entry in
// the global 0x142A8D0D0.


struct SettingGroup;
struct SettingGroupVector;

SettingGroupVector* sub_0000000140D2E560();   // 0x0000000140D2E560
SettingGroup* const& sub_00000001400DB9F0(SettingGroupVector* pGroups, SettingGroup* const& pGroup);   // 0x00000001400DB9F0
SettingGroup* sub_0000000140172F00();   // 0x0000000140172F00
extern SettingGroup* g_0000000142A8D0D0;   // 0x0000000142A8D0D0

// 0x00000001400396D0
void sub_00000001400396D0()
{
    SettingGroupVector* pGroups = sub_0000000140D2E560();
    g_0000000142A8D0D0 = sub_00000001400DB9F0(pGroups, sub_0000000140172F00());
}
