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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_14005CEC0;
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0
struct String_1400B0D20;
String_1400B0D20* sub_00000001400B0D20(String_1400B0D20* pThis, unsigned long long nPos, unsigned long long nCount, const char* pSrc, unsigned long long nSrc);   // 0x00000001400B0D20

struct StringView_140B223F0
{
    const char* pData;
    unsigned long long nSize;
};

// A string with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct String_140B223F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x9B];                     // 0x18

    String_140B223F0(const StringView_140B223F0& tText)
    {
        nSize = 0;
        pData = aBuffer;
        aBuffer[0] = 0;
        const char* pText = tText.pData;
        unsigned long long nLength = tText.nSize;
        nCapacity = 0x800000000000009AULL;
        sub_000000014005CEC0((String_14005CEC0*)this, nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
    ~String_140B223F0()
    {
        if (!(nCapacity & 0x8000000000000000ULL))
            sub_0000000140BB4BD0()->Free(pData);
    }
};

struct Target_140B223F0
{
    virtual void Slot0();
    virtual void* Find(const StringView_140B223F0* pName);
};

// Maps names under one prefix to another prefix and looks them up.
struct Alias_140B223F0
{
    char pad00[0x88];
    Target_140B223F0* pTarget;              // 0x88
    const char* pFrom;                      // 0x90
    unsigned long long nFrom;               // 0x98
    char padA0[0x18];
    const char* pTo;                        // 0xB8
    unsigned long long nTo;                 // 0xC0

    void* Resolve(const StringView_140B223F0& tName);
};

// 0x0000000140B223F0
void* Alias_140B223F0::Resolve(const StringView_140B223F0& tName)
{
    void* pResult = nullptr;
    String_140B223F0 tPath(tName);
    unsigned long long nLeft = nFrom < tPath.nSize ? nFrom : tPath.nSize;
    unsigned long long nCompare = nFrom < nLeft ? nFrom : nLeft;
    if ((!nCompare || !memcmp(tPath.pData, pFrom, nCompare)) && (int)nLeft == (int)nFrom)
    {
        sub_00000001400B0D20((String_1400B0D20*)&tPath, 0, nFrom, pTo, nTo);
        StringView_140B223F0 tView = { tPath.pData, tPath.nSize };
        pResult = pTarget->Find(&tView);
    }
    return pResult;
}
