// Reads *pSize bytes from the file's current position into the buffer; on success the position moves on by the size
// and true comes back, otherwise the error is logged with the file's name and false comes back.
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140B33FE0(void* pState, void* pResult);   // 0x0000000140B33FE0
void* sub_0000000140B2DA50(void* pTact, const char* szName, void* pBuffer, unsigned int nOffset, unsigned int nSize, void* p6, void* p7, unsigned char nFlags, int nMode);   // 0x0000000140B2DA50

// the error names
extern const char* g_0000000141D1C640[];   // 0x0000000141D1C640

struct Tracker_140B29E90
{
    void* p00;                              // 0x00
    char tState[1];                         // 0x08
};

struct FileTact_140B29C00
{
    void* pVtbl;                            // 0x000
    const char* szName;                     // 0x008
    char unk0x010[0x130 - 0x10];
    bool bRaw;                              // 0x130
    char unk0x131[7];
    Tracker_140B29E90* pTracker;            // 0x138
    char unk0x140[8];
    unsigned long long nPosition;           // 0x148

    bool Read(void* pBuffer, unsigned long long* pSize);
};

// 0x0000000140B29C00
bool FileTact_140B29C00::Read(void* pBuffer, unsigned long long* pSize)
{
    void* pOp = sub_0000000140B2DA50(pTracker, szName, pBuffer, (unsigned int)nPosition, (unsigned int)*pSize, nullptr, nullptr, 3, bRaw ? 0 : 4);
    unsigned char nError;
    if (!pTracker)
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Unable to get the result of async op. Invalid tact instance.");
        nError = 3;
    }
    else
        nError = ((unsigned char (*)(void*, void*))sub_0000000140B33FE0)(pTracker->tState, pOp);
    if (nError)
    {
        sub_0000000140BD1C10("FileTact", 4, "<>", 0, "Failed to read: %s | Error (%u): %s", szName, (unsigned int)nError, g_0000000141D1C640[nError]);
        return false;
    }
    nPosition += *pSize;
    return true;
}
