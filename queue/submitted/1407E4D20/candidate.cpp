#include <atomic>

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;                 // 0x08: the original writes this field with a lock too (0x14061D0F3 and 0x14061D107, in 0x14061D0E0)
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the length in 30 bits, and the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline char* Data_1407E4D20(Shared_0000000140614050* p)
{
    char* pText = nullptr;
    if (p)
    {
        pText = p->aText;
        if (p->nLength < 0)
            pText = *(char**)pText;
    }
    return pText;
}
// Tells whether a shared text has any characters.
__forceinline bool HasText_1407E4D20(Shared_0000000140614050* p)
{
    const char* pText = Data_1407E4D20(p);
    int nHas = 0;
    if (pText && *pText)
        nHas = 1;
    return nHas != 0;
}

struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
struct RefObject_00000001415BA140;
extern RefObject_00000001415BA140* g_0000000141E2A1F8;   // 0x0000000141E2A1F8
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

// The characters of a shared text to write to.
__forceinline char* Write_1407E4D20(Shared_0000000140614050* p)
{
    char* pText;
    if (p)
    {
        pText = p->aText;
        if (p->nLength < 0)
            pText = *(char**)pText;
    }
    else
        pText = nullptr;
    return pText;
}
__forceinline void SetLength_1407E4D20(Shared_0000000140614050* p, int nNew)
{
    char* pText = p->aText;
    if (p->nLength < 0)
        pText = *(char**)pText;
    unsigned int n = p->nLength & 0x3FFFFFFF;
    while ((int)(n - nNew) > 1)
    {
        --n;
        pText[n] = 0;
    }
    p->nLength = (p->nLength & 0xC0000000) | (nNew & 0x3FFFFFFF);
}

// Empties a text: in place when nobody else shares it, by taking the shared empty text otherwise.
// 0x00000001407E4D20
void sub_00000001407E4D20(SharedRef_0000000140614050* pText)
{
    if (HasText_1407E4D20(pText->pShared))
    {
        if (pText->pShared->nRefs.load(std::memory_order_relaxed) == 1)
        {
            *Write_1407E4D20(pText->pShared) = 0;
            SetLength_1407E4D20(pText->pShared, 0);
        }
        else
            sub_000000014061D0E0(pText, reinterpret_cast<Shared_0000000140614050*>(g_0000000141E2A1F8));
    }
}
