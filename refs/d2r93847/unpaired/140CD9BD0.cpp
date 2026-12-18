// Dear ImGui's Selectable(const char* label, bool* p_selected, ImGuiSelectableFlags flags, const ImVec2& size_arg)
// (imgui_widgets.cpp, MIT).

struct ImVec2
{
    float x;
    float y;
};

bool sub_0000000140CD9C00(const char* label, bool selected, int flags, const ImVec2& size_arg);   // 0x0000000140CD9C00

// 0x0000000140CD9BD0
bool sub_0000000140CD9BD0(const char* label, bool* p_selected, int flags, const ImVec2& size_arg)
{
    if (sub_0000000140CD9C00(label, *p_selected, flags, size_arg))
    {
        *p_selected = !*p_selected;
        return true;
    }
    return false;
}
