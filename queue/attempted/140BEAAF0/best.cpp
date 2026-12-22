extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// One captured stack frame (0x40 bytes).
struct Obj_140BEA660
{
    Obj_140BEA660();
    void* p0;
    void* p8;
    void* p10;
    int n18;
    bool b1C;
    void* p20[4];
};

struct CONTEXT_140BEAAF0;
struct Output_140BEAAF0;

int sub_0000000140BEDBF0(unsigned long nThreadId, CONTEXT_140BEAAF0* pContext, Obj_140BEA660* pFrames, int nSkip);   // 0x0000000140BEDBF0
void ERRORMANAGER_PrintFrames(unsigned long nThreadId, Obj_140BEA660* pFrames, int nCount, Output_140BEAAF0* pOutput, void* pUser, bool bA, bool bB);   // 0x0000000140BEABE0

// Walks a thread's stack (the calling thread's when no context is given, skipping this frame too) and prints
// up to 128 frames.
// 0x0000000140BEAAF0
void sub_0000000140BEAAF0(unsigned long nThreadId, CONTEXT_140BEAAF0* pContext, Output_140BEAAF0* pOutput, void* pUser, bool bA, bool bB, int nSkip)
{
    Obj_140BEA660 aFrames[128];
    if (!pContext && nThreadId == GetCurrentThreadId())
        ++nSkip;
    int nCount = sub_0000000140BEDBF0(nThreadId, pContext, aFrames, nSkip);
    if (nCount > 0)
    {
        if (nCount > 128)
            nCount = 128;
        ERRORMANAGER_PrintFrames(nThreadId, aFrames, nCount, pOutput, pUser, bA, bB);
    }
}
