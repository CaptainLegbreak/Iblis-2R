// Block-list request completion: logs a failure when the result code is non-zero, then hands the code to the stored
// callback.
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct ICallback_140BC8E00
{
    virtual void Slot0();
    virtual void Invoke(int* pCode, void* pContext);
};

struct Captures_140BC8E00
{
    char pad0[0x28];
    union
    {
        unsigned long long nTagged;   // 0x28
        unsigned char nFlags;
    };
};

struct Lambda_140BC8E00
{
    void* p0;
    Captures_140BC8E00 tCaptures;   // 0x08
};

// 0x0000000140BC8E00
void sub_0000000140BC8E00(Lambda_140BC8E00* pThis, const int* pResult)
{
    Captures_140BC8E00* pCaptures = &pThis->tCaptures;
    int nCode = *pResult;
    if (nCode)
        sub_0000000140B57020("BGSBlockListService", 4, "<>", 0, "Failed to block player");
    ICallback_140BC8E00* pCallback = (pCaptures->nFlags & 1) ? (ICallback_140BC8E00*)(pCaptures->nTagged & ~1ull) : (ICallback_140BC8E00*)&pCaptures->nTagged;
    pCallback->Invoke(&nCode, pCaptures);
}
