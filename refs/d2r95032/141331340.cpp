// Asks a source (a tagged pointer: low bit set means it points at the real one) to fill a temporary lite protobuf
// message and discards it; then, when this object has a handler, passes each entry of the request to 0x140A65580.
#include <string.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_00000001417FB418[];   // 0x00000001417FB418

// The unknown fields, kept as a string with a 16-byte inline buffer (top bit of the capacity: inline).
struct LiteString_141331340
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_141331340()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
    ~LiteString_141331340()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A generated protobuf (2.x) lite message with no fields, 0x38 bytes.
struct Message_141331340
{
    const void* pVtbl;                     // 0x00
    LiteString_141331340 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34

    Message_141331340()
        : pVtbl((const char*)g_00000001417FB418)
    {
        SharedCtor();
    }
    ~Message_141331340()
    {
        pVtbl = (const char*)g_00000001417FB418;
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

struct Source_141331340
{
    virtual void Slot0();
    virtual void Fill(void** ppResult, Message_141331340* pMessage);
};

struct SourceRef_141331340
{
    union
    {
        unsigned long long nTagged;
        unsigned char nTag;
    };

    Source_141331340* Get() const
    {
        if (nTag & 1)
            return reinterpret_cast<Source_141331340*>(nTagged & ~1ull);
        return reinterpret_cast<Source_141331340*>(const_cast<SourceRef_141331340*>(this));
    }
};

struct Entry_141331340
{
    void* pObject;                          // 0x00
    int nValue;                             // 0x08
};

struct Request_141331340
{
    char aUnknown00[0x38];
    Entry_141331340** ppEntries;            // 0x38
    int nEntries;                           // 0x40
};

void sub_0000000140A65580(void* pObject, int nValue);   // 0x0000000140A65580

struct Owner_141331340
{
    char aUnknown00[0x50];
    void* pHandler;                         // 0x50

    void sub_0000000141331340(const Request_141331340& tRequest, const SourceRef_141331340& tSource);
};

// 0x0000000141331340
void Owner_141331340::sub_0000000141331340(const Request_141331340& tRequest, const SourceRef_141331340& tSource)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [&]() -> void
    {
        {
            void* pResult = nullptr;
            Message_141331340 tTemp;
            tSource.Get()->Fill(&pResult, &tTemp);
        }
        if (pHandler)
        {
            for (Entry_141331340** pp = tRequest.ppEntries, **ppEnd = tRequest.ppEntries + tRequest.nEntries; pp != ppEnd; ++pp)
                sub_0000000140A65580((*pp)->pObject, (*pp)->nValue);
        }
    }();
}
