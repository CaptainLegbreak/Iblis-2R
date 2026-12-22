// Source by chat 2r-c104 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// Appends the text of every JSON value in a range to a vector of strings: std::transform with a back inserter.
#include <new>
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct JsonValue_237550
{
    unsigned char bytes[16];
};
struct Transform_14060B240
{
    String_140035890 operator()(const JsonValue_237550& tValue) const;   // 0x0000000140237550
};

struct Inner_14051EDB0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x40];                     // 0x18

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
    void Set(const char* pText, unsigned long long n)
    {
        if (n)
            memcpy(pData, pText, n);
        pData[n] = 0;
        nSize = n;
    }
    Inner_14051EDB0(String_140035890&& tOther)
    {
        nCapacity = 0x800000000000003F;
        nSize = 0;
        pData = aBuffer;
        aBuffer[0] = 0;
        unsigned long long n = tOther.nSize;
        if (n <= 0x3F)
        {
            Set(tOther.pData, n);
        }
        else if (!(tOther.nCapacity & 0x8000000000000000))
        {
            pData = tOther.pData;
            nSize = n;
            nCapacity = tOther.nCapacity & 0x7FFFFFFFFFFFFFFF;
            tOther.pData = tOther.aBuffer;
            tOther.nCapacity = 0x800000000000000F;
            tOther.nSize = 0;
            tOther.aBuffer[0] = 0;
        }
        else
        {
            sub_000000014005CDA0((String_140035890*)this, tOther.pData, n);
        }
    }
    ~Inner_14051EDB0()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Vector_14060B060
{
    Inner_14051EDB0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x000000014060B060
    void PushBack(Inner_14051EDB0&& tValue)
    {
        unsigned long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (pData + nSize) Inner_14051EDB0(static_cast<Inner_14051EDB0&&>(nIndex < nSize ? pData[nIndex] : tValue));
        ++nSize;
    }
};

struct BackInserter_14060B240
{
    Vector_14060B060* pVector;
};

// 0x000000014060B240
BackInserter_14060B240* sub_000000014060B240(BackInserter_14060B240* pResult, const JsonValue_237550* pFirst, const JsonValue_237550* pLast,
    BackInserter_14060B240 tOut, Transform_14060B240 tTransform)
{
    for (; pFirst != pLast; ++pFirst)
    {
        String_140035890 tText = tTransform(*pFirst);
        tOut.pVector->PushBack(static_cast<String_140035890&&>(tText));
    }
    *pResult = tOut;
    return pResult;
}
