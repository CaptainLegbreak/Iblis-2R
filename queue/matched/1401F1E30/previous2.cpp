struct Widget;
struct D2Object140D33A80Strc;
struct ControlPanel {
    unsigned char pad[360];
    void* source;
    unsigned char gap[128];
    unsigned char buffer[16];
    Widget* first;
    Widget* second;
    void* third;
    void* fourth;
};

void sub_0000000140663BF0(void* pBuffer, void* pSource, void* pExtra); // 0x0000000140663BF0
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x0000000140667600
void* sub_0000000140667550(D2Object140D33A80Strc*, const char*); // 0x0000000140667550
extern const char g_000000014171E7E8[]; // 0x000000014171E7E8
extern const char g_000000014171E800[]; // 0x000000014171E800
extern const char g_0000000141721308[]; // 0x0000000141721308
extern const char g_0000000141721318[]; // 0x0000000141721318

// 0x00000001401F1E30
void sub_00000001401F1E30(ControlPanel* panel)
{
    sub_0000000140663BF0(panel->buffer, panel->source, nullptr);
    Widget* root = reinterpret_cast<Widget*>(panel);
    panel->second = UI_FindDescendantByName(root, g_000000014171E7E8);
    panel->first = UI_FindDescendantByName(root, g_000000014171E800);
    D2Object140D33A80Strc* object = reinterpret_cast<D2Object140D33A80Strc*>(panel);
    panel->third = sub_0000000140667550(object, g_0000000141721308);
    panel->fourth = sub_0000000140667550(object, g_0000000141721318);
}
