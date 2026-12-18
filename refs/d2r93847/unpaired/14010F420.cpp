// D2R-only (npcmenu.cpp): sets a UI flag, named by its 64-bit name hash, to true. Written from the disassembly.

struct Unk_14010F420_UI;

Unk_14010F420_UI* sub_00000001408461C0();   // 0x00000001408461C0
void sub_00000001400FC280(Unk_14010F420_UI* pUI, unsigned long long nNameHash, const bool& bValue);   // 0x00000001400FC280

// 0x000000014010F420
void sub_000000014010F420()
{
    Unk_14010F420_UI* pUI = sub_00000001408461C0();
    const bool bValue = true;
    sub_00000001400FC280(pUI, 0x6EC266C97AC2A9D4ull, bValue);
}
