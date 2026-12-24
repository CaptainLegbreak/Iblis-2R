// Asks a source (a tagged pointer: low bit set means it points at the real one) to fill a temporary lite protobuf
// message and discards that message, then stores the update under its key and hands the stored item to the listener.
#include <string.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern void* g_000000014170DFC0[];   // 0x000000014170DFC0

// The unknown fields, kept as a string with a 16-byte inline buffer (top bit of the capacity: inline).
struct LiteString_1412E0760
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1412E0760()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
    ~LiteString_1412E0760()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// A generated protobuf (2.x) lite message with no fields, 0x38 bytes.
struct Message_1412E0760
{
    const void* pVtbl;                     // 0x00
    LiteString_1412E0760 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34

    Message_1412E0760()
        : pVtbl((const char*)g_000000014170DFC0)
    {
        SharedCtor();
    }
    ~Message_1412E0760()
    {
        pVtbl = (const char*)g_000000014170DFC0;
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

struct Source_1412E0760
{
    virtual void Slot0();
    virtual void Fill(void** ppResult, Message_1412E0760* pMessage);
};

struct SourceRef_1412E0760
{
    union
    {
        unsigned long long nTagged;
        unsigned char nTag;
    };

    Source_1412E0760* Get() const
    {
        if (nTag & 1)
            return reinterpret_cast<Source_1412E0760*>(nTagged & ~1ull);
        return reinterpret_cast<Source_1412E0760*>(const_cast<SourceRef_1412E0760*>(this));
    }
};

struct Update_1412E0760
{
    char unk0x00[0x38];
    unsigned long long nKey;                 // 0x38
};
// The keyed items the owner holds.
void Get(void* pMap, unsigned long long nKey, const Update_1412E0760& tFrom);   // 0x00000001412E32C0
struct Map_1412E2AD0;
void* sub_00000001412E2AD0(const Map_1412E2AD0* pMap, unsigned long long nKey);   // 0x00000001412E2AD0

struct Listener_1412E0760
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Notify(void* pItem);
};

struct Owner_1412E0760
{
    char aUnknown00[0x28];
    Listener_1412E0760 tListener;   // 0x28
    char aUnknown30[0x70 - 0x30];
    char aItems[0x38];              // 0x68

    void sub_00000001412E0760(const Update_1412E0760& tFrom, const SourceRef_1412E0760& tSource);
};

// 0x00000001412E0760
void Owner_1412E0760::sub_00000001412E0760(const Update_1412E0760& tFrom, const SourceRef_1412E0760& tSource)
{
    {
        void* pResult = nullptr;
        Message_1412E0760 tTemp;
        tSource.Get()->Fill(&pResult, &tTemp);
    }
    Get(aItems, tFrom.nKey, tFrom);
    void* pItem = sub_00000001412E2AD0(reinterpret_cast<Map_1412E2AD0*>(aItems), tFrom.nKey);
    tListener.Notify(pItem);
}
