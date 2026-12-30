
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)
__forceinline void* Alloc_14079D6B0(unsigned long long nSize, unsigned long long nAlign)
{
    if (nSize == 0)
        return nullptr;
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
__forceinline void Free_14079D6B0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Stream_14079D6B0
{
    virtual void Close();
    virtual unsigned long long Read(void* pTo, unsigned long long nSize);
    virtual unsigned long long Write(const void* pFrom, unsigned long long nSize);
    virtual unsigned long long Tell();
    virtual void SeekSet();
    virtual void SeekCurrent();
    virtual unsigned long long Size();
};
template <class T>
__forceinline void* New_14079D6B0(unsigned int n) { return Alloc_14079D6B0(static_cast<unsigned long long>(n) * sizeof(T), 16); }
void sub_0000000140795160(unsigned int* pFlags, void* p2, ...);   // 0x0000000140795160
bool sub_000000014079D990(void* pUnused, const char* pText, unsigned int nLength, unsigned int* pLine, void* pA, void* pB, unsigned int* pReport);   // 0x000000014079D990

__forceinline bool Parse(char* pText, unsigned int nSize, void* pA, void* pB, unsigned int* pReport)
{
    pText[nSize] = 0;
    unsigned int nLine = 0;
    return sub_000000014079D990(nullptr, pText, nSize, &nLine, pA, pB, pReport);
}
// Reads the rest of a stream as text and parses it.
// 0x000000014079D6B0
bool sub_000000014079D6B0(void* pUnused, void* pA, void* pB, Stream_14079D6B0* pStream, unsigned int* pReport)
{
    const unsigned int nSize = static_cast<unsigned int>(pStream->Size()) - static_cast<unsigned int>(pStream->Tell());
    char* const pText = static_cast<char*>(New_14079D6B0<char>(nSize + 1));
    if (!pText)
        return false;
    if (pStream->Read(pText, nSize) != nSize)
    {
        sub_0000000140795160(pReport, (void*)"Text loader: Failed reading input stream");
        Free_14079D6B0(pText);
        return false;
    }
    const bool bLoaded = Parse(pText, nSize, pA, pB, pReport);
    Free_14079D6B0(pText);
    return bLoaded;
}
