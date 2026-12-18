// Dear ImGui's RadioButton(const char* label, int* v, int v_button) (imgui_widgets.cpp, MIT).

bool sub_0000000140CD8B20(const char* label, bool active);   // 0x0000000140CD8B20

// 0x0000000140CD8AF0
bool sub_0000000140CD8AF0(const char* label, int* v, int v_button)
{
    const bool pressed = sub_0000000140CD8B20(label, *v == v_button);
    if (pressed)
        *v = v_button;
    return pressed;
}
