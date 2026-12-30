#include <intrin.h>
#include <atomic>
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
__forceinline void Free_14078BBE0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

extern int g_0000000141C48F60;   // 0x0000000141C48F60
// The characters of a shared text, after their count and length.
struct RefObject_000000014152B9A0
{
    virtual void Destroy(int bFree);        // 0x00
    volatile long nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    int n14;
    unsigned int nCapacity;                 // 0x18
    int n1C;
    union { char aText[16]; char* pText; }; // 0x20: the characters, or the address of them

    __forceinline char* Data()
    {
        char* p = aText;
        if (nLength < 0)
            p = pText;
        return p;
    }
    __forceinline void SetLength(unsigned int nNew)
    {
        char* const pData = Data();
        unsigned int nOld = nLength & 0x3FFFFFFF;
        const int nCut = nOld - nNew;
        for (int i = 1; i < nCut; ++i)
            pData[--nOld] = 0;
        nLength ^= (nLength ^ nNew) & 0x3FFFFFFF;
    }
};
__forceinline void AddRef_14078BBE0(RefObject_000000014152B9A0* p) { if (p) ++*(std::atomic<int>*)&p->nRefs; }
__forceinline void Release_14078BBE0(RefObject_000000014152B9A0* p)
{
    if (p && (*(std::atomic<int>*)&p->nRefs)-- == 1)
    {
        p->Destroy(0);
        Free_14078BBE0(p);
    }
}
struct Raw_14078BBE0 { RefObject_000000014152B9A0* p; };
__declspec(noalias) Raw_14078BBE0* sub_0000000140773860(Raw_14078BBE0* pOut, const char* pText, int nLength);   // 0x0000000140773860
// iblis: differs it returns the text it fills, and the original reads that returned address right after the call
// Lets go of the text in t, whose address is p already.
__forceinline void Release_14078BBE0(RefObject_000000014152B9A0* p, Raw_14078BBE0& t)
{
    if ((*(std::atomic<int>*)&p->nRefs)-- == 1)
    {
        RefObject_000000014152B9A0* const pLast = t.p;
        pLast->Destroy(0);
        Free_14078BBE0(pLast);
    }
}
extern RefObject_000000014152B9A0* g_0000000141D3AF48;   // 0x0000000141D3AF48

extern "C" __declspec(dllimport) int WideCharToMultiByte(unsigned int nCodePage, unsigned long nFlags, const unsigned short* pIn, int nIn, char* pOut, int nOut, const char* szDefault, int* pUsedDefault);

__forceinline unsigned int Convert_14078BBE0(char* pOut, unsigned int nOut, const unsigned short* pIn, unsigned int nIn)
{
    if (!pOut || !pIn)
        return 0;
    const unsigned int nNew = WideCharToMultiByte(0, 0, pIn, nIn, pOut, nOut, "?", nullptr);
    if (nNew <= nOut)
        memset(pOut + nNew, 0, nOut - nNew + 1);
    return nNew;
}
// Makes a shared text of at most nBytes from wide characters, in the code page of the system; the empty text when
// nothing could be converted.
// 0x000000014078BBE0
Raw_14078BBE0* sub_000000014078BBE0(Raw_14078BBE0* pOut, const unsigned short* pText, unsigned int nLength, unsigned int nBytes)
{
    if (nLength)
    {
        Raw_14078BBE0 tText;
        sub_0000000140773860(&tText, nullptr, nBytes);
        RefObject_000000014152B9A0* const p = tText.p;
        const unsigned int nNew = Convert_14078BBE0(p->Data(), nBytes, pText, nLength);
        if (nNew)
        {
            p->SetLength(nNew);
            pOut->p = p;
            ++*(std::atomic<int>*)&p->nRefs;
            Release_14078BBE0(p, tText);
            return pOut;
        }
        Release_14078BBE0(p, tText);
    }
    RefObject_000000014152B9A0* const pEmpty = g_0000000141D3AF48;
    pOut->p = pEmpty;
    AddRef_14078BBE0(pEmpty);
    return pOut;
}
