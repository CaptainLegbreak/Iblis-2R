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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nRequired);   // 0x000000014005CEC0

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_1402A5050
{
    char* pData;                            // 0x00
    unsigned long long nSize;             // 0x08
    long long nRoom;                        // 0x10
    char aText[0xA0];                       // 0x18

    __forceinline String_1402A5050(const char* pSource)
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
            sub_000000014005CEC0((String_140035890*)this, n);
            if (n)
                memcpy(pData, pSource, n);
        }
        else
        {
            n = 0;
            nRoom = (long long)0x800000000000009AULL;
            sub_000000014005CEC0((String_140035890*)this, 0);
        }
        pData[n] = 0;
        nSize = n;
    }
    __forceinline ~String_1402A5050()
    {
        if (nRoom >= 0)
        {
            void* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Vector_1405F5F60
{
    String_1402A5050* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void PushBack(String_1402A5050&& tValue);   // 0x00000001405F5F60
};

void sub_00000001408E4880(const char* pName);   // 0x00000001408E4880
extern Vector_1405F5F60 g_0000000141E26660;   // 0x0000000141E26660

static __forceinline int CompareText(const String_1402A5050& tLeft, const char* pRight)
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

// 0x00000001405F2360
bool sub_00000001405F2360(const char* pName)
{
    sub_00000001408E4880(pName);
    String_1402A5050* const pEnd = g_0000000141E26660.pData + g_0000000141E26660.nSize;
    for (String_1402A5050* p = g_0000000141E26660.pData; p != pEnd; ++p)
    {
        if (CompareText(*p, pName) == 0)
            return true;
    }
    String_1402A5050 sName(pName);
    g_0000000141E26660.PushBack(static_cast<String_1402A5050&&>(sName));
    return true;
}
