// Block-list request completion: logs a failure when the result code is non-zero, then hands the code to the stored
// callback.
void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct ICallback_140C44110
{
    virtual void Slot0();
    virtual void Invoke(int* pCode, void* pContext);
};

struct Captures_140C44110
{
    char pad0[0x28];
    union
    {
        unsigned long long nTagged;   // 0x28
        unsigned char nFlags;
    };
};

struct Lambda_140C44110
{
    void* p0;
    Captures_140C44110 tCaptures;   // 0x08
};

// 0x0000000140C44110
void sub_0000000140C44110(Lambda_140C44110* pThis, const int* pResult)
{
    Captures_140C44110* pCaptures = &pThis->tCaptures;
    int nCode = *pResult;
    if (nCode)
        sub_0000000140BD1C10("BGSBlockListService", 4, "<>", 0, "Failed to unblock player");
    ICallback_140C44110* pCallback = (pCaptures->nFlags & 1) ? (ICallback_140C44110*)(pCaptures->nTagged & ~1ull) : (ICallback_140C44110*)&pCaptures->nTagged;
    pCallback->Invoke(&nCode, pCaptures);
}
