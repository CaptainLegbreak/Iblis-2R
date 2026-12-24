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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct JsonValue_237550
{
    unsigned char bytes[16];
};
struct Transform_14059C390
{
    String_1400357E0 operator()(const JsonValue_237550& tValue) const;   // 0x00000001401F2800
};

struct Inner_1404B0A80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x40];                     // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    void Set(const char* pText, unsigned long long n)
    {
        if (n)
            memcpy(pData, pText, n);
        pData[n] = 0;
        nSize = n;
    }
    Inner_1404B0A80(String_1400357E0&& tOther)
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
            sub_000000014005CDB0((String_1400357E0*)this, tOther.pData, n);
        }
    }
    ~Inner_1404B0A80()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Vector_14059C1B0
{
    Inner_1404B0A80* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x000000014059C1B0
    void PushBack(Inner_1404B0A80&& tValue)
    {
        unsigned long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (pData + nSize) Inner_1404B0A80(static_cast<Inner_1404B0A80&&>(nIndex < nSize ? pData[nIndex] : tValue));
        ++nSize;
    }
};

struct BackInserter_14059C390
{
    Vector_14059C1B0* pVector;
};

// 0x000000014059C390
BackInserter_14059C390* sub_000000014059C390(BackInserter_14059C390* pResult, const JsonValue_237550* pFirst, const JsonValue_237550* pLast,
    BackInserter_14059C390 tOut, Transform_14059C390 tTransform)
{
    for (; pFirst != pLast; ++pFirst)
    {
        String_1400357E0 tText = tTransform(*pFirst);
        tOut.pVector->PushBack(static_cast<String_1400357E0&&>(tText));
    }
    *pResult = tOut;
    return pResult;
}
