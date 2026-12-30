// iblis: eh:sc
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};
struct String_14009FF10;
String_14009FF10* sub_000000014009FF10(String_14009FF10* pThis, unsigned long long nPos, unsigned long long nCount, const char* pSrc, unsigned long long nSrc);   // 0x000000014009FF10

struct StringView_140AA8520
{
    const char* pData;
    unsigned long long nSize;
};

// non-original name: an object with an empty destructor makes the compiler lay out the return as the original does.
struct ScopeObject
{
    ~ScopeObject() {}
};
// Text that belongs to someone else.
struct TextView
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08

    TextView(const char* pTextIn, unsigned long long nLengthIn) : pText(pTextIn), nLength(nLengthIn) {}
    int Compare(const TextView& tOther) const
    {
        unsigned long long nCompare = nLength;
        if (tOther.nLength < nLength)
            nCompare = tOther.nLength;
        if (nCompare)
        {
            int nResult = memcmp(pText, tOther.pText, nCompare);
            if (nResult)
                return nResult;
        }
        return (int)(nLength - tOther.nLength);
    }
};
// A string with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct String_140AA8520
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative when the memory is not owned
    char aBuffer[0x9B];                     // 0x18

    String_140AA8520(const StringView_140AA8520& tText)
    {
        const unsigned long long nLength = tText.nSize;
        nSize = 0;
        pData = aBuffer;
        aBuffer[0] = 0;
        const char* pText = tText.pData;
        nCapacity = (long long)0x800000000000009AULL;
        ((String_1400357E0*)this)->reserve(nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
    // 0x000000014005FB00
    ~String_140AA8520() noexcept(false)
    {
        ScopeObject tScope;   // non-original: no code, see ScopeObject
        if (nCapacity & 0x8000000000000000ull)
            return;
        void* pMemory = pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
};

struct Target_140AA8520
{
    virtual void Slot0();
    virtual void* Find(const StringView_140AA8520* pName);
};

// Maps names under one prefix to another prefix and looks them up.
struct Alias_140AA8520
{
    char pad00[0x88];
    Target_140AA8520* pTarget;              // 0x88
    TextView tFrom;                         // 0x90
    char padA0[0x18];
    const char* pTo;                        // 0xB8
    unsigned long long nTo;                 // 0xC0

};

// The parameter goes to its use through a small class: that leaves its argument slot free, as in the original.
template <class T> struct ParamHold { T v; ParamHold(T p) : v(p) {} };
// 0x0000000140AA8520
void* sub_0000000140AA8520(Alias_140AA8520* pThis, const StringView_140AA8520* pName)
{
    ParamHold<const StringView_140AA8520*> tHold(pName);
    String_140AA8520 tPath(*tHold.v);
    if (TextView(tPath.pData, pThis->tFrom.nLength < tPath.nSize ? pThis->tFrom.nLength : tPath.nSize).Compare(pThis->tFrom) == 0)
    {
        sub_000000014009FF10((String_14009FF10*)&tPath, 0, pThis->tFrom.nLength, pThis->pTo, pThis->nTo);
        StringView_140AA8520 tView = { tPath.pData, tPath.nSize };
        return pThis->pTarget->Find(&tView);
    }
    return nullptr;
}
