// D2R-only: sets the UI property named by its 64-bit name hash to 2 (0x140109A30), then sets UI variable 3 to false
// (0x1400CDE00). Written from the disassembly.

struct Unk_14010F420_UI;

Unk_14010F420_UI* sub_00000001408461C0();   // 0x00000001408461C0
void sub_0000000140109A30(Unk_14010F420_UI* pUI, unsigned long long nNameHash, const int& nValue);   // 0x0000000140109A30
void sub_00000001400CDE00(int nId, bool bValue);   // 0x00000001400CDE00

// 0x0000000140119F30
void sub_0000000140119F30()
{
    {
        Unk_14010F420_UI* pUI = sub_00000001408461C0();
        const int nValue = 2;
        sub_0000000140109A30(pUI, 0x7D8F57E3857C067Dull, nValue);
    }
    sub_00000001400CDE00(3, false);
}
