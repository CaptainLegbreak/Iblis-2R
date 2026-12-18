// ImGui::MemAlloc (Dear ImGui, MIT): counts the allocation in the context's IO metrics, then allocates through
// the user allocator.

struct ImGuiContext
{
    char _unk0x0000[0x3BC];
    int MetricsActiveAllocations;                      // +0x3BC (IO.MetricsActiveAllocations)
};

typedef void* (*ImGuiMemAllocFunc)(size_t nSize, void* pUserData);

extern ImGuiContext* GImGui_00000001434F0E50;   // 0x00000001434F0E50
extern ImGuiMemAllocFunc GImAllocatorAllocFunc_00000001427E1E50;   // 0x00000001427E1E50
extern void* GImAllocatorUserData_00000001434F0E60;   // 0x00000001434F0E60

// 0x0000000140CEDE20
void* sub_0000000140CEDE20_MemAlloc(size_t nSize)
{
    if (ImGuiContext* pContext = GImGui_00000001434F0E50)
    {
        pContext->MetricsActiveAllocations++;
    }

    return GImAllocatorAllocFunc_00000001427E1E50(nSize, GImAllocatorUserData_00000001434F0E60);
}
