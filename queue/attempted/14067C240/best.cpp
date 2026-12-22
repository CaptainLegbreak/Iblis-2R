// Advances the panel's animation by a time step: whole frames step the frame (wrapping when it loops, else
// clamping at either end and stopping), the rest is kept as the fraction; a stopped animation notifies when asked.
extern "C" float __cdecl floorf(float fValue);   // 0x00000001415A8098

struct PrimaryFrames { char pad[204]; int count; };
struct AlternateFrames { char pad[20]; int count; };
struct FrameBuffer {
    PrimaryFrames* primary;
    AlternateFrames* alternate;
};
struct sub_000000014066C040_Panel {
    char pad[136];
    FrameBuffer* pActive;
    int frame;
    char gap[116];
    void* pSource;
    void* pPending;
    char space[24];
    FrameBuffer aBuffer;
    float rate;
    bool bLoop;                 // 0x144
    bool bPlaying;              // 0x145
    unsigned __int64 timestamp;
    float fraction;             // 0x150
    bool bNotify;               // 0x154
};
struct UI {
    char pad0[185];
    bool bEnabled;
};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590

struct PanelVtbl_14067C240
{
    void* aSlots[9];
    void (*Stopped)(sub_000000014066C040_Panel* pThis, int n);     // 0x48
    void (*Finished)(sub_000000014066C040_Panel* pThis, int n);    // 0x50
};

__forceinline int FrameCount_14067C240(const FrameBuffer* current)
{
    int count = 1;
    bool enabled = g_0000000141EF6910 ? g_0000000141EF6910->bEnabled : g_0000000141EDE590 > 0.0f;
    if (enabled) {
        if (current->primary)
            count = current->primary->count;
    } else if (current->alternate) {
        count = current->alternate->count;
    }
    return count;
}

// 0x000000014067C240
void sub_000000014067C240(sub_000000014066C040_Panel* panel, float fTime)
{
    float fPosition = fTime * panel->rate + panel->fraction;
    float fWhole = floorf(fPosition);
    panel->fraction = fPosition - fWhole;
    FrameBuffer* current = panel->pActive;
    if (panel->bLoop) {
        int count = FrameCount_14067C240(current);
        panel->frame = ((int)fWhole + panel->frame) % count;
        panel->frame = (panel->frame + count) % count;
        return;
    }
    panel->frame += (int)fWhole;
    if (panel->frame >= FrameCount_14067C240(panel->pActive)) {
        panel->frame = FrameCount_14067C240(panel->pActive) - 1;
        panel->fraction = 1.0f;
        panel->bPlaying = false;
    } else if (panel->frame < 0) {
        panel->fraction = 0.0f;
        panel->bPlaying = false;
        panel->frame = 0;
    }
    if (!panel->bPlaying && panel->bNotify) {
        PanelVtbl_14067C240* pVtbl = *(PanelVtbl_14067C240**)panel;
        pVtbl->Finished(panel, 0);
        pVtbl = *(PanelVtbl_14067C240**)panel;
        pVtbl->Stopped(panel, 0);
    }
}
