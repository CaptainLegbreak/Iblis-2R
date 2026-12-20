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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570 { Element_000000014009A570** ppMap; unsigned long long nMapSize, nOffset, nSize; };
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0
struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pData, unsigned long long nSize);   // 0x000000014005CDA0

// Frees the string's heap buffer unless the buffer isn't its own.
static __forceinline void DestroyLine_00000001406615D0(String_140035890* pLine)
{
    if ((long long)pLine->nCapacity >= 0)
    {
        char* p = pLine->pData;
        sub_0000000140BB4BD0()->Free(p);
    }
}

struct Text_00000001406615D0
{
    const char* pText;                  // 0x00
    unsigned long long nLength;         // 0x08
};

struct History_00000001406615D0
{
    int nMaxLines;                              // 0x00
    char pad04[0xC3A6C];
    Deque_000000014009A570 tLines;              // 0xC3A70
};

// 0x00000001406615D0
void sub_00000001406615D0(History_00000001406615D0* pThis, const Text_00000001406615D0* pText)
{
    sub_000000014005CDA0(reinterpret_cast<String_140035890*>(sub_000000014009A6D0(&pThis->tLines)), pText->pText,
                         pText->nLength);
    if (pThis->tLines.nSize > (unsigned long long)(long long)pThis->nMaxLines)
    {
        String_140035890* pOldest = reinterpret_cast<String_140035890*>(
            &pThis->tLines.ppMap[(pThis->tLines.nOffset >> 3) & (pThis->tLines.nMapSize - 1)][pThis->tLines.nOffset & 7]);
        DestroyLine_00000001406615D0(pOldest);
        --pThis->tLines.nSize;
        ++pThis->tLines.nOffset;
    }
}
