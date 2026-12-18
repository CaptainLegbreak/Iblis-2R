// Captures the caller's stack (skipping this frame too) into pFrames; returns the frame count.

extern "C" __declspec(dllimport) unsigned short __stdcall RtlCaptureStackBackTrace(unsigned long nFramesToSkip, unsigned long nFramesToCapture, void** pBackTrace, unsigned long* pBackTraceHash);

// 0x0000000140A57790
int sub_0000000140A57790(int nFramesToSkip, void** pFrames, unsigned long nFramesToCapture)
{
    return RtlCaptureStackBackTrace(nFramesToSkip + 1, nFramesToCapture, pFrames, nullptr);
}
