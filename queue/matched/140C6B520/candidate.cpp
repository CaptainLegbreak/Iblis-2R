// Kick request completion: reports the result (a failure message naming the member and the stream), then hands the
// code to the stored callback.
struct Captures_140C6B520
{
    char tStream[0x28];          // 0x00
    char tMember[0x28];          // 0x28
    union
    {
        unsigned long long nTagged;   // 0x50
        unsigned char nFlags;
    };
};

struct Lambda_140C6B520
{
    void* p0;
    Captures_140C6B520 tCaptures;   // 0x08
};

struct ICallback_140C6B520
{
    virtual void Slot0();
    virtual void Invoke(int* pCode, void* pMember, void* pStream);
};

void sub_0000000140C695D0(Lambda_140C6B520* pThis, const char* szFormat, void* pMember, void* pStream, int* pCode);   // 0x0000000140C695D0

// 0x0000000140C6B520
void sub_0000000140C6B520(Lambda_140C6B520* pThis, const int* pResult)
{
    Captures_140C6B520* pCaptures = &pThis->tCaptures;
    int nCode = *pResult;
    sub_0000000140C695D0(pThis, "Failed to kick %s from stream %s", pCaptures->tMember, pCaptures->tStream, &nCode);
    ICallback_140C6B520* pCallback = (pCaptures->nFlags & 1) ? (ICallback_140C6B520*)(pCaptures->nTagged & ~1ull) : (ICallback_140C6B520*)&pCaptures->nTagged;
    pCallback->Invoke(&nCode, pCaptures->tMember, pCaptures->tStream);
}
