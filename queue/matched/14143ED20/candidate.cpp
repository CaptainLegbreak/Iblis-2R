extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

// A wide-character output buffer: [pWrite, pWriteEnd) is free space; Overflow (slot 11) takes one character when it
// is full and returns 0xFFFF on failure.
struct WideBuffer_14143ED20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual unsigned short Overflow(unsigned short nChar);

    char pad8[0x28 - 0x8];
    wchar_t* pWrite;                        // 0x28
    wchar_t* pWriteEnd;                     // 0x30

    long long Write(const wchar_t* pText, long long nCount);
};

inline long long Smaller(long long nLeft, long long nRight) { return (unsigned long long)nLeft <= (unsigned long long)nRight ? nLeft : nRight; }

// Copies as much as fits, flushing through Overflow one character at a time when full; returns how many were
// written.
// 0x000000014143ED20
long long WideBuffer_14143ED20::Write(const wchar_t* pText, long long nCount)
{
    const wchar_t* pStart = pText;
    const wchar_t* pEnd = pText + nCount;
    while (nCount)
    {
        long long nAvail = pWriteEnd - pWrite;
        if (!nAvail)
        {
            if (Overflow(*pText) == 0xFFFF)
                break;
            ++pText;
            nAvail = pWriteEnd - pWrite;
            --nCount;
        }
        memcpy(pWrite, pText, Smaller(nCount, nAvail) * sizeof(wchar_t));
        pWrite += Smaller(nCount, nAvail);
        pText += Smaller(nCount, nAvail);
        nCount = pEnd - pText;
    }
    return pText - pStart;
}
