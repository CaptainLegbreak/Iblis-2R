#include "D2R/Allocator.h"

void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0

// The engine-allocator std::string (MSVC layout).
struct String_140752A90
{
    union
    {
        char* pData;
        char aBuffer[0x10];
    };
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18

    String_140752A90() { nSize = 0; nCapacity = 0xF; aBuffer[0] = 0; }
    String_140752A90(const String_140752A90& tOther);   // 0x0000000140B46FA0
    // iblis: differs the copy constructor, as the vector copy 0x141440E60 calls it with the source
    ~String_140752A90()
    {
        if (nCapacity >= 0x10)
            sub_0000000140752EC0(pData, nCapacity + 1);
    }
    const char* Data() const { return nCapacity >= 0x10 ? pData : aBuffer; }
    String_140752A90& operator=(const String_140752A90& tOther);
};
String_140752A90* sub_0000000140752A90(String_140752A90* pThis, const char* pData, unsigned long long nSize);   // 0x0000000140752A90

inline String_140752A90& String_140752A90::operator=(const String_140752A90& tOther)
{
    if (this != &tOther)
    {
        unsigned long long n = tOther.nSize;
        sub_0000000140752A90(this, tOther.Data(), n);
    }
    return *this;
}

struct Key_1414A6C70
{
    unsigned long long a[3];
};

struct Entry_1414A6C70
{
    Key_1414A6C70 tKey;                     // 0x00
    String_140752A90 sText;                 // 0x18
    unsigned long long nValue;              // 0x38

    Entry_1414A6C70(const String_140752A90& s, const Key_1414A6C70& k, unsigned long long v)
    {
        Key_1414A6C70 tCopy = k;
        sText = s;
        tKey = tCopy;
        nValue = v;
    }
    Entry_1414A6C70(const Entry_1414A6C70&) = default;
};

// std::deque<Entry> with one element per block.
struct Deque_1414A6C70
{
    void* pProxy;                           // 0x00
    Entry_1414A6C70** ppMap;                // 0x08
    unsigned long long nMapSize;            // 0x10
    unsigned long long nOffset;             // 0x18
    unsigned long long nSize;               // 0x20

    void Growmap(unsigned long long nCount);   // 0x00000001414A77E0

    void push_back(const Entry_1414A6C70& tEntry)
    {
        if (nMapSize <= nSize + 1)
            Growmap(1);
        nOffset &= nMapSize - 1;
        unsigned long long nBlock = (nMapSize - 1) & (nOffset + nSize);
        if (!ppMap[nBlock])
            ppMap[nBlock] = (Entry_1414A6C70*)GetAllocator()->Allocate(sizeof(Entry_1414A6C70), 0x10);
        new (ppMap[nBlock]) Entry_1414A6C70(tEntry);
        ++nSize;
    }
};

struct Queue_1414A6C70
{
    char pad00[0x28];
    Deque_1414A6C70 tEntries;               // 0x28

    bool Push(const String_140752A90& sText, const Key_1414A6C70& tKey, unsigned long long nValue);
};

// 0x00000001414A6C70
bool Queue_1414A6C70::Push(const String_140752A90& sText, const Key_1414A6C70& tKey, unsigned long long nValue)
{
    tEntries.push_back(Entry_1414A6C70(sText, tKey, nValue));
    return false;
}
