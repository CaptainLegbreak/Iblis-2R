#include "D2R/Allocator.h"

void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90

// The engine-allocator std::string (MSVC layout).
struct String_1407C3660
{
    union
    {
        char* pData;
        char aBuffer[0x10];
    };
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18

    String_1407C3660() { nSize = 0; nCapacity = 0xF; aBuffer[0] = 0; }
    String_1407C3660(const String_1407C3660& tOther);   // 0x0000000140BC12E0
    // iblis: differs the copy constructor, as the vector copy 0x1414CF490 calls it with the source
    ~String_1407C3660()
    {
        if (nCapacity >= 0x10)
            sub_00000001407C3A90(pData, nCapacity + 1);
    }
    const char* Data() const { return nCapacity >= 0x10 ? pData : aBuffer; }
    String_1407C3660& operator=(const String_1407C3660& tOther);
};
String_1407C3660* sub_00000001407C3660(String_1407C3660* pThis, const char* pData, unsigned long long nSize);   // 0x00000001407C3660

inline String_1407C3660& String_1407C3660::operator=(const String_1407C3660& tOther)
{
    if (this != &tOther)
    {
        unsigned long long n = tOther.nSize;
        sub_00000001407C3660(this, tOther.Data(), n);
    }
    return *this;
}

struct Key_1415352B0
{
    unsigned long long a[3];
};

struct Entry_1415352B0
{
    Key_1415352B0 tKey;                     // 0x00
    String_1407C3660 sText;                 // 0x18
    unsigned long long nValue;              // 0x38

    Entry_1415352B0(const String_1407C3660& s, const Key_1415352B0& k, unsigned long long v)
    {
        Key_1415352B0 tCopy = k;
        sText = s;
        tKey = tCopy;
        nValue = v;
    }
    Entry_1415352B0(const Entry_1415352B0&) = default;
};

// std::deque<Entry> with one element per block.
struct Deque_1415352B0
{
    void* pProxy;                           // 0x00
    Entry_1415352B0** ppMap;                // 0x08
    unsigned long long nMapSize;            // 0x10
    unsigned long long nOffset;             // 0x18
    unsigned long long nSize;               // 0x20

    void Growmap(unsigned long long nCount);   // 0x0000000141535E20

    void push_back(const Entry_1415352B0& tEntry)
    {
        if (nMapSize <= nSize + 1)
            Growmap(1);
        nOffset &= nMapSize - 1;
        unsigned long long nBlock = (nMapSize - 1) & (nOffset + nSize);
        if (!ppMap[nBlock])
            ppMap[nBlock] = (Entry_1415352B0*)GetAllocator()->Allocate(sizeof(Entry_1415352B0), 0x10);
        new (ppMap[nBlock]) Entry_1415352B0(tEntry);
        ++nSize;
    }
};

struct Queue_1415352B0
{
    char pad00[0x28];
    Deque_1415352B0 tEntries;               // 0x28

    bool Push(const String_1407C3660& sText, const Key_1415352B0& tKey, unsigned long long nValue);
};

// 0x00000001415352B0
bool Queue_1415352B0::Push(const String_1407C3660& sText, const Key_1415352B0& tKey, unsigned long long nValue)
{
    tEntries.push_back(Entry_1415352B0(sText, tKey, nValue));
    return false;
}
