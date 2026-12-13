struct Renderer_1409F86D0;

void sub_00000001409F8310(Renderer_1409F86D0* pThis, int nWidth, int nHeight);   // 0x00000001409F8310
void sub_00000001409F7CF0(Renderer_1409F86D0* pThis, void* pTarget, void* pPending, void* pData, bool bFlag);   // 0x00000001409F7CF0

struct Renderer_1409F86D0
{
    char unk0x0000[0x10];
    char aTarget[0x48DC - 0x10];            // 0x0010
    bool bResizeQueued;                     // 0x48DC
    bool bResizing;                         // 0x48DD
    char unk0x48DE;                         // 0x48DE
    bool bDirty;                            // 0x48DF
    char unk0x48E0[0x4918 - 0x48E0];
    char aPending[0x08];                    // 0x4918
    void* pPendingData;                     // 0x4920
    char unk0x4928[0x4938 - 0x4928];
    int nWidth;                             // 0x4938
    int nHeight;                            // 0x493C
    bool bHasPending;                       // 0x4940
};

// Applies a queued resize: resizes to the stored size, replays the pending work onto the target if any, then
// marks the renderer dirty and clears the queued flags.
// 0x00000001409F86D0
void sub_00000001409F86D0(Renderer_1409F86D0* pThis)
{
    if (!pThis->bResizeQueued)
        return;
    pThis->bResizing = true;
    sub_00000001409F8310(pThis, pThis->nWidth, pThis->nHeight);
    if (pThis->bHasPending)
        sub_00000001409F7CF0(pThis, pThis->aTarget, pThis->aPending, pThis->pPendingData, true);
    pThis->bDirty = true;
    pThis->bResizeQueued = false;
    pThis->bResizing = false;
    pThis->bHasPending = false;
}
