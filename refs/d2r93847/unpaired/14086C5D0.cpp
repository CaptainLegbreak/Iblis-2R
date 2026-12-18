// Debug UI: "Active" and "Visible" checkboxes on the flags at +0x50 and +0x51 (0x140CCB7A0). Written from the
// disassembly.

struct sub_000000014086C5D0_Self
{
    char _unk0x00[0x50];
    bool bActive;                                    // +0x50
    bool bVisible;                                   // +0x51
};

bool sub_0000000140CCB7A0(const char* szLabel, bool* pValue);   // 0x0000000140CCB7A0
// iblis: differs ImGui::Checkbox(label, bool*) returns bool; the tree has an untyped first argument and a pointer result

// 0x000000014086C5D0
void sub_000000014086C5D0(sub_000000014086C5D0_Self* pSelf)
{
    sub_0000000140CCB7A0("Active", &pSelf->bActive);
    sub_0000000140CCB7A0("Visible", &pSelf->bVisible);
}
