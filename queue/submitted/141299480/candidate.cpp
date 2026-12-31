
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// The array's iterator: a pointer in a class of its own, as the original's container has it.
template <class T>
struct ArrayIterator
{
    T* p;
    ArrayIterator(T* pItem) : p(pItem) {}
    T& operator*() const { return *p; }
    ArrayIterator& operator++() { ++p; return *this; }
    bool operator!=(const ArrayIterator& tOther) const { return p != tOther.p; }
};
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                  // 0x00
    unsigned long long nSize;     // 0x08
    unsigned long long nCapacity; // 0x10  top bit: pData is the local buffer
    char aBuffer[16];             // 0x18
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0

    String_1400357E0() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { *pData = 0; }
    __forceinline String_1400357E0(const String_1400357E0& tOther) { sub_000000014005CDB0(this, tOther.pData, tOther.nSize); }
    String_1400357E0& operator=(const String_1400357E0& tOther)
    {
        assign(tOther.pData, tOther.nSize);
        return *this;
    }
    String_1400357E0& operator+=(const String_1400357E0& tOther)
    {
        append(tOther.pData, tOther.nSize);
        return *this;
    }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct StringArray_141299480
{
    String_1400357E0* pData;      // 0x00
    unsigned long long nSize;     // 0x08
};

inline void Assign(String_1400357E0& tTo, String_1400357E0 tFrom)
{
    tTo = tFrom;
}
// 0x0000000141299480
String_1400357E0 sub_0000000141299480(const StringArray_141299480& tParts, String_1400357E0 tSeparator)
{
    String_1400357E0 tResult;
    bool bFirst = true;
    String_1400357E0* pEnd = tParts.pData + tParts.nSize;
    for (ArrayIterator<String_1400357E0> p = tParts.pData; p != pEnd; ++p)
    {
        if (!bFirst)
            tResult += tSeparator;
        String_1400357E0 tPart;
        Assign(tPart, *p);
        tResult += tPart;
        bFirst = false;
    }
    return tResult;
}
