extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct PayloadInfo_14008D6F0;

struct Payload_1413832F0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_140035890(const String_140035890& other);
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

inline String_140035890::String_140035890(const String_140035890& other)
{
    sub_000000014005CDA0(this, other.pData, other.nSize);
}

struct Array_6818C0
{
    String_140035890* data;
    unsigned long long size;
    unsigned long long capacity;

    Array_6818C0(const Array_6818C0& other) : data(0), size(0), capacity(0)
    {
        Construct(other.data, other.data + other.size);
    }
    void Construct(const String_140035890* begin, const String_140035890* end);   // 0x00000001406818C0
};

struct RefCount_140090FE0
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_140090FE0(RefCount_140090FE0* pRep)
{
    long nCount = pRep->nUses;
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

// A reference that is made strong on copy; it is left empty when the object is already gone.
struct StrongRef_141148190
{
    void* pObject;
    RefCount_140090FE0* pRep;

    StrongRef_141148190(const StrongRef_141148190& other) : pObject(other.pObject), pRep(other.pRep)
    {
        if (pRep && !IncrementIfNonZero_140090FE0(pRep))
            pObject = nullptr;
    }
};

struct Record_141148190
{
    Payload_1413832F0 tFirst;               // 0x00
    Payload_1413832F0 tSecond;              // 0x28
    float aValues[8];                       // 0x50
    unsigned long long n70;                 // 0x70
    unsigned long long n78;                 // 0x78
    StrongRef_141148190 tRef;               // 0x80
    Array_6818C0 tStrings;                  // 0x90
    unsigned long long nA8;                 // 0xA8
    String_140035890 tName;                 // 0xB0

    Record_141148190(const Record_141148190& other);
};

// 0x0000000141148190
Record_141148190::Record_141148190(const Record_141148190& other) = default;
