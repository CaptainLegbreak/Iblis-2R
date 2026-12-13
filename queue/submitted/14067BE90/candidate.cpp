struct PrimaryFrames { char pad[204]; int count; };
struct AlternateFrames { char pad[20]; int count; };
struct FrameBuffer {
    PrimaryFrames* primary;
    AlternateFrames* alternate;
};
struct sub_000000014066C040_Panel {
    char pad[136];
    void* pActive;
    int frame;
    char gap[116];
    void* pSource;
    void* pPending;
    char space[24];
    FrameBuffer aBuffer;
    float rate;
    unsigned __int64 timestamp;
};
struct UI {
    char pad0[185];
    bool bEnabled;
};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590
void sub_0000000140663BF0(void* pBuffer, void* pSource, void* pExtra); // 0x0000000140663BF0
void sub_000000014066BB00(sub_000000014066C040_Panel* pThis); // 0x000000014066BB00
typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38; // 0x0000000141D1CA38
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

// 0x000000014067BE90
void sub_000000014067BE90(sub_000000014066C040_Panel* panel)
{
    FrameBuffer* buffer = &panel->aBuffer;
    if (panel->pPending)
        sub_0000000140663BF0(buffer, panel->pSource, nullptr);
    panel->pActive = buffer;
    sub_000000014066BB00(panel);
    __int64 counter;
    QueryPerformanceCounter(&counter);
    unsigned __int64 ticks = counter;
    unsigned __int64 frequency = g_0000000141D1CA38();
    unsigned __int64 now = (ticks / frequency) * 1000000000 + (ticks % frequency) * 1000000000 / frequency;
    panel->timestamp = now;
    if (panel->rate < 0.0f) {
        int count = 1;
        FrameBuffer* current = static_cast<FrameBuffer*>(panel->pActive);
        bool enabled = g_0000000141EF6910 ? g_0000000141EF6910->bEnabled : g_0000000141EDE590 > 0.0f;
        if (enabled) {
            if (current->primary)
                count = current->primary->count;
        } else if (current->alternate) {
            count = current->alternate->count;
        }
        panel->frame = count - 1;
    }
}
