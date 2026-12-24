extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct PayloadInfo_14007E0E0;

struct Payload_1412F4B00
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_1400357E0(const String_1400357E0& other);
};

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

inline String_1400357E0::String_1400357E0(const String_1400357E0& other)
{
    sub_000000014005CDB0(this, other.pData, other.nSize);
}

struct Array_6818C0
{
    String_1400357E0* data;
    unsigned long long size;
    unsigned long long capacity;

    Array_6818C0(const Array_6818C0& other) : data(0), size(0), capacity(0)
    {
        Construct(other.data, other.data + other.size);
    }
    void Construct(const String_1400357E0* begin, const String_1400357E0* end);   // 0x0000000140611F10
};

struct RefCount_140080350
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_140080350(RefCount_140080350* pRep)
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
struct StrongRef_1410C3B50
{
    void* pObject;
    RefCount_140080350* pRep;

    StrongRef_1410C3B50(const StrongRef_1410C3B50& other) : pObject(other.pObject), pRep(other.pRep)
    {
        if (pRep && !IncrementIfNonZero_140080350(pRep))
            pObject = nullptr;
    }
};

struct Record_1410C3B50
{
    Payload_1412F4B00 tFirst;               // 0x00
    Payload_1412F4B00 tSecond;              // 0x28
    float aValues[8];                       // 0x50
    unsigned long long n70;                 // 0x70
    unsigned long long n78;                 // 0x78
    StrongRef_1410C3B50 tRef;               // 0x80
    Array_6818C0 tStrings;                  // 0x90
    unsigned long long nA8;                 // 0xA8
    String_1400357E0 tName;                 // 0xB0

    Record_1410C3B50(const Record_1410C3B50& other);
};

// 0x00000001410C3B50
Record_1410C3B50::Record_1410C3B50(const Record_1410C3B50& other) = default;
