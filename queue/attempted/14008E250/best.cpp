// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Functor
{
    const void* pVtbl;
    char aCapture[8];
};
extern const char g_0000000141717548[];   // 0x0000000141717548
void sub_000000014006B8F0(void* pTo, const void* pFrom);   // 0x000000014006B8F0
extern const char g_0000000141718CB0[];   // 0x0000000141718CB0

// Copies a type-erased callable into the buffer.
// 0x000000014008E250
Functor* sub_000000014008E250(const Functor* pThis, Functor* pBuffer)
{
    pBuffer->pVtbl = g_0000000141717548;
    sub_000000014006B8F0(pBuffer->aCapture, pThis->aCapture);
    pBuffer->pVtbl = g_0000000141718CB0;
    return pBuffer;
}
