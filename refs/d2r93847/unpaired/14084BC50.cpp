// 0x000000014084BC50  D2UI event: set its text
// D2R-only (widget UI): copies a string into the event's text (a copy made through the UI message pool,
// 0x140846010: +0x08 allocates, +0x20 releases), releasing the text it held, and marks the text as owned.
// Returns the event, as the BVT caller 0x1402D3320 uses it.
// The allocator's slot is read into a function pointer first: the original loads it into r9 and calls r9, and a
// plain virtual call gives `call [r9 + 8]`.

extern "C" unsigned long long strlen(const char* str);
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(strlen)

struct D2UIMessageStrc;

struct D2UIMessagePoolStrc
{
    virtual void Fn00();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);   // +0x08
    virtual void Fn10();
    virtual void Fn18();
    virtual void Release(D2UIMessageStrc* pMessage);   // +0x20
};

D2UIMessagePoolStrc* sub_0000000140846010();   // 0x0000000140846010

struct D2UITextHolderStrc
{
    D2UIMessageStrc* pText;

    __forceinline void Reset(D2UIMessageStrc* pNew)
    {
        D2UIMessageStrc* pOldText = pText;
        pText = pNew;
        if (pOldText)
        {
            D2UIMessagePoolStrc* pPool = sub_0000000140846010();
            pPool->Release(pOldText);
        }
    }
};

struct D2UIEventStrc
{
    unsigned char pad0x000[0x110];
    D2UITextHolderStrc tText;                        // +0x110
    bool bOwnsText;                                  // +0x118

    D2UIEventStrc* SetText(const char* szText);
};

// 0x000000014084BC50
D2UIEventStrc* D2UIEventStrc::SetText(const char* szText)
{
    if (szText)
    {
        const unsigned long long nSize = strlen(szText) + 1;
        D2UIMessagePoolStrc* pPool = sub_0000000140846010();
        void* (*pfAllocate)(D2UIMessagePoolStrc*, unsigned long long, unsigned long long) = reinterpret_cast<void* (*)(D2UIMessagePoolStrc*, unsigned long long, unsigned long long)>((*reinterpret_cast<void***>(pPool))[1]);
        D2UIMessageStrc* pNew = static_cast<D2UIMessageStrc*>(pfAllocate(pPool, nSize, 1));
        tText.Reset(pNew);
        memcpy(tText.pText, szText, nSize);
        bOwnsText = true;
    }

    return this;
}
