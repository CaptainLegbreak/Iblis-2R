// Makes a shared string out of multi-byte text: room for as many characters as bytes, converted, then cut to the length
// that came out. No text, or none that converts, gives the shared empty string.
#include <atomic>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;   // 0x08
};
class RefObject_000000014152BD40;
extern RefObject_000000014152BD40* g_0000000141D3BC30;   // 0x0000000141D3BC30

struct StringData_14078B910 : Shared_00000001405A5060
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

struct SharedRef_00000001405A5060;
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_000000014078B730(SharedRef_00000001405A5060* pRef, const wchar_t* szText, unsigned int nLength);   // 0x000000014078B730
unsigned int sub_000000014078B330(wchar_t* pOut, unsigned int nOut, const char* pText, unsigned int nText);   // 0x000000014078B330

struct SharedRef_00000001405A5060
{
    StringData_14078B910* pShared;

    __forceinline SharedRef_00000001405A5060(const wchar_t* szText, unsigned int nLength) { sub_000000014078B730(this, szText, nLength); }
    __forceinline SharedRef_00000001405A5060(const SharedRef_00000001405A5060& tOther) : pShared(tOther.pShared)
    {
        if (pShared)
            pShared->nRefs++;
    }
    __forceinline SharedRef_00000001405A5060(StringData_14078B910* p) : pShared(p)
    {
        if (pShared)
            pShared->nRefs++;
    }
    __forceinline static void Delete(Shared_00000001405A5060* pMemory)
    {
        pMemory->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pMemory, 0);
        else
            sub_0000000140771F10(pMemory, 0);
    }
    __forceinline ~SharedRef_00000001405A5060()
    {
        if (pShared && pShared->nRefs-- == 1)
            Delete(pShared);
    }
};

// The string under construction: a reference with something more behind it that this function never uses. The image keeps
// it in 16 bytes of its frame, where a lone reference would go to a home slot.
struct Builder_14078BA70 : SharedRef_00000001405A5060
{
    int nUnk08;

    __forceinline Builder_14078BA70(const wchar_t* szText, unsigned int nLength) : SharedRef_00000001405A5060(szText, nLength) {}
};

// 0x000000014078BA70
SharedRef_00000001405A5060 sub_000000014078BA70(const char* pText, unsigned int nText, unsigned int nMax)
{
    if (nMax)
    {
        Builder_14078BA70 tNew(nullptr, nMax);
        if (tNew.pShared)
        {
            const unsigned int nWritten = sub_000000014078B330(tNew.pShared->GetText(), nMax, pText, nText);
            if (nWritten)
            {
                if (nWritten != nMax)
                    tNew.pShared->SetLength(nWritten);
                return tNew;
            }
        }
    }
    return SharedRef_00000001405A5060((StringData_14078B910*)g_0000000141D3BC30);
}
