// Debug panel: a checkbox (0x140CCB7A0, Dear ImGui's Checkbox(label, &value) by its use) bound to a bool
// setting: reads it (0x140A17520), and when the checkbox changes it writes the new value (0x140A189D0) and
// saves (0x140A184C0). Returns whether it changed.

bool sub_0000000140A17520(void* pSetting);   // 0x0000000140A17520
bool sub_0000000140CCB7A0(void* pObject, bool* pValue);   // 0x0000000140CCB7A0
// iblis: differs the result is tested as a bool (test al,al): ImGui::Checkbox returns whether the value changed
void sub_0000000140A189D0(void* pObject, bool bValue);   // 0x0000000140A189D0
// iblis: differs this caller passes a second argument (a bool) to 0x140A189D0
void sub_0000000140A184C0(void* pObject);   // 0x0000000140A184C0

// 0x0000000140182200
bool sub_0000000140182200(void* pLabel, void* pSetting)
{
    bool bValue = sub_0000000140A17520(pSetting);
    if (sub_0000000140CCB7A0(pLabel, &bValue))
    {
        sub_0000000140A189D0(pSetting, bValue);
        sub_0000000140A184C0(pSetting);
        return true;
    }
    return false;
}
