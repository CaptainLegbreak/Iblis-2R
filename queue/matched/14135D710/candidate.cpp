// Source by chat 2r-cl07 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
typedef struct _iobuf FILE;
extern "C" int __cdecl fclose(FILE* pFile);
extern "C" int __cdecl fopen_s(FILE** ppFile, const wchar_t* pPath, const wchar_t* pMode);   // 0x0000000141582420
// iblis: differs this entry is the wide-character open in the image (paths and modes are converted to UTF-16 first)
int sub_0000000141582BF4(void* pFile, long nOffset, int nOrigin);   // 0x0000000141582BF4
// iblis: differs it is fseek; callers pass the origin in r8 and test the result

// Turns open-mode flags (1 append, 4 binary, 8 read, 0x10 write, 0x20 truncate; 2 is ignored) into an fopen mode string.
// Defined here as LTCG saw it: the caller keeps the path in r8 across the call.
static __declspec(noinline) const char* sub_0000000141143480(void* pUnused, unsigned int nFlags)
{
    switch (nFlags & ~2u)
    {
    case 0x10:
    case 0x30:
        return "wt";
    case 0x01:
    case 0x11:
        return "at";
    case 0x08:
        return "rt";
    case 0x18:
        return "r+t";
    case 0x38:
        return "w+t";
    case 0x09:
    case 0x19:
        return "a+t";
    case 0x14:
    case 0x34:
        return "wb";
    case 0x05:
    case 0x15:
        return "ab";
    case 0x0C:
        return "rb";
    case 0x1C:
        return "r+b";
    case 0x3C:
        return "w+b";
    case 0x0D:
    case 0x1D:
        return "a+b";
    }
    return nullptr;
}

struct FileStream_14135D710
{
    const void* pVtbl;              // 0x00
    void* p08;                      // 0x08
    void* p10;                      // 0x10
    void* p18;                      // 0x18
    void* p20;                      // 0x20
    void* p28;                      // 0x28
    void* p30;                      // 0x30
    FILE* pFile;                    // 0x38
    bool bOpen;                     // 0x40
};

// Opens a UTF-16 path with the mode the flags give (the mode string widened character by character); flag 2 then
// seeks to the end. Returns the stream, or null when it is already open or the open fails.
// 0x000000014135D710
FileStream_14135D710* sub_000000014135D710(FileStream_14135D710* pThis, const wchar_t* pPath, unsigned int nFlags)
{
    if (pThis->pFile)
        return nullptr;
    const char* pMode = sub_0000000141143480(pThis, nFlags);
    if (!pMode)
        return nullptr;
    wchar_t szMode[4];
    wchar_t* pOut = szMode;
    const char* p = pMode;
    char c = *p++;
    while (c)
    {
        *pOut++ = (wchar_t)c;
        c = *p++;
    }
    *pOut = 0;
    if (fopen_s(&pThis->pFile, pPath, szMode) != 0)
        return nullptr;
    return [&]() -> FileStream_14135D710*
    {
        if (nFlags & 2)
        {
            if (sub_0000000141582BF4(pThis->pFile, 0, 2) != 0)
            {
                fclose(pThis->pFile);
                pThis->pFile = nullptr;
            }
        }
        pThis->bOpen = true;
        return pThis;
    }();
}
