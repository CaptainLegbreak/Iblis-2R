// Adds a name to a list of names unless the list already holds it.
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(memcpy, memcmp, strlen)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_14025D300
{
    char* pData;                            // 0x00
    unsigned long long nSize;             // 0x08
    long long nRoom;                        // 0x10
    char aText[0xA0];                       // 0x18

    __forceinline String_14025D300(const char* pSource)
    {
        nSize = 0;
        pData = aText;
        nRoom = (long long)0x800000000000000FULL;
        *pData = 0;
        unsigned long long n;
        if (*pSource)
        {
            n = strlen(pSource);
            nRoom = (long long)0x800000000000009AULL;
            ((String_1400357E0*)this)->reserve(n);
            if (n)
                memcpy(pData, pSource, n);
        }
        else
        {
            n = 0;
            nRoom = (long long)0x800000000000009AULL;
            ((String_1400357E0*)this)->reserve(0);
        }
        pData[n] = 0;
        nSize = n;
    }
    __forceinline ~String_14025D300()
    {
        if (nRoom >= 0)
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Vector_1405870C0
{
    String_14025D300* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void PushBack(String_14025D300&& tValue);   // 0x00000001405870C0
};

void sub_0000000140873450(const char* pName);   // 0x0000000140873450
extern Vector_1405870C0 g_0000000141D373E0;   // 0x0000000141D373E0

static __forceinline int CompareText(const String_14025D300& tLeft, const char* pRight)
{
    const unsigned long long nRight = *pRight ? strlen(pRight) : 0;
    const unsigned long long nCount = nRight < tLeft.nSize ? nRight : tLeft.nSize;
    if (nCount)
    {
        const int nOrder = memcmp(tLeft.pData, pRight, nCount);
        if (nOrder)
            return nOrder;
    }
    return (int)tLeft.nSize - (int)nRight;
}

// 0x0000000140583540
bool sub_0000000140583540(const char* pName)
{
    sub_0000000140873450(pName);
    String_14025D300* const pEnd = g_0000000141D373E0.pData + g_0000000141D373E0.nSize;
    for (String_14025D300* p = g_0000000141D373E0.pData; p != pEnd; ++p)
    {
        if (CompareText(*p, pName) == 0)
            return true;
    }
    String_14025D300 sName(pName);
    g_0000000141D373E0.PushBack(static_cast<String_14025D300&&>(sName));
    return true;
}
