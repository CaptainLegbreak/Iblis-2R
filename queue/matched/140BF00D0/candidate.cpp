// Kick request completion: reports the result (a failure message naming the member and the stream), then hands the
// code to the stored callback.
struct Captures_140BF00D0
{
    char tStream[0x28];          // 0x00
    char tMember[0x28];          // 0x28
    union
    {
        unsigned long long nTagged;   // 0x50
        unsigned char nFlags;
    };
};

struct Lambda_140BF00D0
{
    void* p0;
    Captures_140BF00D0 tCaptures;   // 0x08
};

struct ICallback_140BF00D0
{
    virtual void Slot0();
    virtual void Invoke(int* pCode, void* pMember, void* pStream);
};

void sub_0000000140BEE180(Lambda_140BF00D0* pThis, const char* szFormat, void* pMember, void* pStream, int* pCode);   // 0x0000000140BEE180

// 0x0000000140BF00D0
void sub_0000000140BF00D0(Lambda_140BF00D0* pThis, const int* pResult)
{
    Captures_140BF00D0* pCaptures = &pThis->tCaptures;
    int nCode = *pResult;
    sub_0000000140BEE180(pThis, "Failed to kick %s from stream %s", pCaptures->tMember, pCaptures->tStream, &nCode);
    ICallback_140BF00D0* pCallback = (pCaptures->nFlags & 1) ? (ICallback_140BF00D0*)(pCaptures->nTagged & ~1ull) : (ICallback_140BF00D0*)&pCaptures->nTagged;
    pCallback->Invoke(&nCode, pCaptures->tMember, pCaptures->tStream);
}
