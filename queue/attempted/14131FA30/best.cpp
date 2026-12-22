struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount_p);   // 0x0000000140069E00

struct String_140035890
{
    char* pData;                  // 0x00
    unsigned long long nSize;     // 0x08
    unsigned long long nCapacity; // 0x10  top bit: pData is the local buffer
    char aBuffer[16];             // 0x18

    String_140035890() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { *pData = 0; }
    __forceinline String_140035890(const String_140035890& tOther) { sub_000000014005CDA0(this, tOther.pData, tOther.nSize); }
    String_140035890& operator=(const String_140035890& tOther)
    {
        sub_0000000140069E00(this, tOther.pData, Param2_140069E00{ tOther.nSize });
        return *this;
    }
    String_140035890& operator+=(const String_140035890& tOther)
    {
        sub_000000014005F130(this, tOther.pData, tOther.nSize);
        return *this;
    }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct StringArray_14131FA30
{
    String_140035890* pData;      // 0x00
    unsigned long long nSize;     // 0x08
};

// 0x000000014131FA30
String_140035890 sub_000000014131FA30(const StringArray_14131FA30& tParts, String_140035890 tSeparator)
{
    String_140035890 tResult;
    bool bFirst = true;
    String_140035890* pEnd = tParts.pData + tParts.nSize;
    for (String_140035890* p = tParts.pData; p != pEnd; ++p)
    {
        if (!bFirst)
            tResult += tSeparator;
        String_140035890 tPart;
        {
            String_140035890 tCopy(*p);
            tPart = tCopy;
        }
        tResult += tPart;
        bFirst = false;
    }
    return tResult;
}
