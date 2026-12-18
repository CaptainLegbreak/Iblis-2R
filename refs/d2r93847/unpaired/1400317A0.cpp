// Dynamic initializer (stands for the compiler's ??__E symbol): adds the setting group 0x1400DCE50 returns to the
// registry 0x140D2E560 gives (0x1400DB9F0 takes it by reference and returns the stored entry) and keeps the entry in
// the global 0x142A2DAA0.


struct SettingGroup;
struct SettingGroupVector;

SettingGroupVector* sub_0000000140D2E560();   // 0x0000000140D2E560
SettingGroup* const& sub_00000001400DB9F0(SettingGroupVector* pGroups, SettingGroup* const& pGroup);   // 0x00000001400DB9F0
SettingGroup* sub_00000001400DCE50();   // 0x00000001400DCE50
extern SettingGroup* g_0000000142A2DAA0;   // 0x0000000142A2DAA0

// 0x00000001400317A0
void sub_00000001400317A0()
{
    SettingGroupVector* pGroups = sub_0000000140D2E560();
    g_0000000142A2DAA0 = sub_00000001400DB9F0(pGroups, sub_00000001400DCE50());
}
