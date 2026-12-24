#include <new>
#include <string.h>

struct IAllocator_140AB8090
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Adapter_140AB60C0;
Adapter_140AB60C0* sub_0000000140AB60C0();   // 0x0000000140AB60C0

extern const char g_00000001415C0FD0[1];   // 0x00000001415C0FD0

inline unsigned long long Length_140AD6670(const char* sz)
{
    unsigned long long n = 0xFFFFFFFFFFFFFFFF;
    do
        ++n;
    while (sz[n]);
    return n;
}

struct Block_140AB8090
{
    unsigned int aValues[4] = {};           // 0x00
    unsigned int nLast = 0;                 // 0x10
};

// Text of up to 23 bytes kept in place, else in storage of the allocator the first word names; that word's low bit
// marks text kept in place.
struct Base_140B54620
{
    inline Base_140B54620(Adapter_140AB60C0* pAllocator)
    {
        tShort.aBuffer[0] = 0;
        tShort.nRoom = 23;
        nTaggedAllocator = reinterpret_cast<unsigned long long>(pAllocator) | 1;
    }

    union
    {
        unsigned long long nTaggedAllocator;    // 0x00
        unsigned long long bInPlace : 1;
    };
    union
    {
        struct
        {
            char* pData;                    // 0x08
            unsigned int nSize;             // 0x10
            unsigned int nCapacity;         // 0x14
        } tLong;
        struct
        {
            char aBuffer[23];               // 0x08
            unsigned char nRoom;            // 0x1F
        } tShort;
    };

};
struct SsoString_140B54620 : Base_140B54620
{
    __forceinline SsoString_140B54620(const char* sz);
    __forceinline ~SsoString_140B54620()
    {
        if (!(reinterpret_cast<const unsigned char&>(nTaggedAllocator) & 1))
            reinterpret_cast<IAllocator_140AB8090*>(nTaggedAllocator & ~1ULL)->Free(tLong.pData);
    }
};
void sub_0000000140B54620(SsoString_140B54620* pString, unsigned int nPos, const void* pBytes, unsigned int nLength);   // 0x0000000140B54620

__forceinline SsoString_140B54620::SsoString_140B54620(const char* sz) : Base_140B54620(sub_0000000140AB60C0())
{
    sub_0000000140B54620(this, 0, sz, static_cast<unsigned int>(strlen(sz)));
}

struct Entry_140AB8090
{
    Block_140AB8090 tFirst;                 // 0x00
    Block_140AB8090 tSecond;                // 0x14
    SsoString_140B54620 tText;              // 0x28

    __forceinline Entry_140AB8090() : tText(g_00000001415C0FD0) {}
};

struct Array_140AB8090
{
    IAllocator_140AB8090* pAllocator;       // 0x00
    Entry_140AB8090* pData;                 // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14

    static __forceinline void Destroy(Entry_140AB8090* pEntry, unsigned long long nCount)
    {
        for (; nCount; --nCount, ++pEntry)
            pEntry->~Entry_140AB8090();
    }
    void Reserve(unsigned int nWanted);   // 0x0000000140AB8090
    void Resize(unsigned int nWanted);
};

// Sets the number of entries: drops the ones past the end, or adds empty ones.
// 0x0000000140AD6670
void Array_140AB8090::Resize(unsigned int nWanted)
{
    if (nWanted < nSize)
    {
        Destroy(pData + nWanted, nSize - nWanted);
    }
    else
    {
        if (nWanted > nCapacity)
            Reserve(nWanted);
        for (unsigned int n = nSize; n < nWanted; ++n)
            new (pData + n) Entry_140AB8090();
    }
    nSize = nWanted;
}
