// iblis: std:c++17
struct ImGuiContext
{
    char _unk0x00[0x3BC];
    int MetricsActiveAllocations;                    // +0x3BC (IO.MetricsActiveAllocations)
};

typedef void (*ImGuiMemFreeFunc)(void* ptr, void* user_data);

extern ImGuiContext* GImGui_00000001434F0E50;   // 0x00000001434F0E50
extern ImGuiMemFreeFunc g_00000001427E1E58;   // 0x00000001427E1E58
extern void* GImAllocatorUserData_00000001434F0E60;   // 0x00000001434F0E60

// ImGui::MemFree (Dear ImGui, MIT): GImAllocatorFreeFunc and GImAllocatorUserData.
// 0x0000000140CEDE40
void sub_0000000140CEDE40(void* ptr)
{
    if (ptr)
        if (ImGuiContext* ctx = GImGui_00000001434F0E50)
            ctx->MetricsActiveAllocations--;
    return (*g_00000001427E1E58)(ptr, GImAllocatorUserData_00000001434F0E60);
}
