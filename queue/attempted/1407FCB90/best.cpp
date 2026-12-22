// Makes a shared string out of multi-byte text: room for as many characters as bytes, converted, then cut to the length
// that came out. No text, or none that converts, gives the shared empty string.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};
class RefObject_00000001415BA4E0;
extern RefObject_00000001415BA4E0* g_0000000141E2AEE0;   // 0x0000000141E2AEE0

struct StringData_1407FCA30 : Shared_0000000140614050
{
    int nLength;          // 0x10: length in the low 30 bits, a negative value keeps the text on the heap
    wchar_t* pHeap;       // 0x18
    wchar_t aInline[4];   // 0x20

    wchar_t* GetText()
    {
        return nLength >= 0 ? aInline : pHeap;
    }
    void SetLength(unsigned int nNew)
    {
        wchar_t* pText = GetText();
        unsigned int n = nLength & 0x3FFFFFFF;
        const int nCut = n - nNew;
        for (int i = 1; i < nCut; ++i)
        {
            --n;
            pText[n] = 0;
        }
        nLength ^= (nLength ^ nNew) & 0x3FFFFFFF;
    }
};

struct SharedRef_0000000140614050;
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_00000001407FC850(SharedRef_0000000140614050* pRef, const wchar_t* szText, unsigned int nLength);   // 0x00000001407FC850
unsigned int sub_00000001407FC450(wchar_t* pOut, unsigned int nOut, const char* pText, unsigned int nText);   // 0x00000001407FC450

struct SharedRef_0000000140614050
{
    StringData_1407FCA30* pShared;

    __forceinline SharedRef_0000000140614050(const wchar_t* szText, unsigned int nLength) { sub_00000001407FC850(this, szText, nLength); }
    __forceinline SharedRef_0000000140614050(const SharedRef_0000000140614050& tOther) : pShared(tOther.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
    __forceinline SharedRef_0000000140614050(StringData_1407FCA30* p) : pShared(p)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
    __forceinline static void Delete(Shared_0000000140614050* pMemory)
    {
        pMemory->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pMemory, 0);
        else
            sub_00000001407E3030(pMemory, 0);
    }
    __forceinline ~SharedRef_0000000140614050()
    {
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            Delete(pShared);
    }
};

struct View_1407FCB90
{
    const char* p;
    unsigned int n;
};
struct Conv
{
    View_1407FCB90 v;
    __forceinline unsigned int Run(wchar_t* o, unsigned int m) const { return sub_00000001407FC450(o, m, v.p, v.n); }
};
// 0x00000001407FCB90
SharedRef_0000000140614050 sub_00000001407FCB90(const char* pText, unsigned int nText, unsigned int nMax)
{
    const Conv v = { { pText, nText } };
    if (nMax)
    {
        SharedRef_0000000140614050 tNew(nullptr, nMax);
        if (tNew.pShared)
        {
            const unsigned int nWritten = v.Run(tNew.pShared->GetText(), nMax);
            if (nWritten)
            {
                if (nWritten != nMax)
                    tNew.pShared->SetLength(nWritten);
                return tNew;
            }
        }
    }
    return SharedRef_0000000140614050((StringData_1407FCA30*)g_0000000141E2AEE0);
}
