// Appends a copy of the text to the bounded line history, then drops the oldest line once the history holds more
// lines than the limit.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70 { Element_0000000140089E70** ppMap; unsigned long long nMapSize, nOffset, nSize; };
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0
struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pData, unsigned long long nSize);   // 0x000000014005CDB0

// Frees the string's heap buffer unless the buffer isn't its own.
static __forceinline void DestroyLine_00000001405F1C10(String_1400357E0* pLine)
{
    if ((long long)pLine->nCapacity >= 0)
    {
        char* p = pLine->pData;
        sub_0000000140B3AC60()->Free(p);
    }
}

struct Text_00000001405F1C10
{
    const char* pText;                  // 0x00
    unsigned long long nLength;         // 0x08
};

struct History_00000001405F1C10
{
    int nMaxLines;                              // 0x00
    char pad04[0xC3A6C];
    Deque_0000000140089E70 tLines;              // 0xC3A70
};

// 0x00000001405F1C10
void sub_00000001405F1C10(History_00000001405F1C10* pThis, const Text_00000001405F1C10* pText)
{
    sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(sub_0000000140089FD0(&pThis->tLines)), pText->pText,
                         pText->nLength);
    if (pThis->tLines.nSize > (unsigned long long)(long long)pThis->nMaxLines)
    {
        String_1400357E0* pOldest = reinterpret_cast<String_1400357E0*>(
            &pThis->tLines.ppMap[(pThis->tLines.nOffset >> 3) & (pThis->tLines.nMapSize - 1)][pThis->tLines.nOffset & 7]);
        DestroyLine_00000001405F1C10(pOldest);
        --pThis->tLines.nSize;
        ++pThis->tLines.nOffset;
    }
}
