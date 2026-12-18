// Dear ImGui (MIT): ImGui::PlotHistogram, the values_getter overload: forwards to PlotEx (0x140CD7C30) with
// ImGuiPlotType_Histogram (1). Placeholder names as names.csv has them.

struct ImVec2
{
    float x, y;
    constexpr ImVec2() : x(0.0f), y(0.0f) {}
    constexpr ImVec2(float _x, float _y) : x(_x), y(_y) {}
};

enum ImGuiPlotType
{
    ImGuiPlotType_Lines,
    ImGuiPlotType_Histogram
};

void sub_0000000140CD7C30(ImGuiPlotType plot_type, const char* label, float (*values_getter)(void* data, int idx), void* data, int values_count, int values_offset, const char* overlay_text, float scale_min, float scale_max, ImVec2 frame_size);   // 0x0000000140CD7C30

// 0x0000000140CD8430
void sub_0000000140CD8430(const char* label, float (*values_getter)(void* data, int idx), void* data, int values_count, int values_offset, const char* overlay_text, float scale_min, float scale_max, ImVec2 graph_size)
{
    sub_0000000140CD7C30(ImGuiPlotType_Histogram, label, values_getter, data, values_count, values_offset, overlay_text, scale_min, scale_max, graph_size);
}
