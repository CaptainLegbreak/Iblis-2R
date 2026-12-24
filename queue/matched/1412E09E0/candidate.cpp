// Asks a source (a tagged pointer: low bit set means it points at the real one) to fill a temporary lite protobuf
// message and discards that message, then tells the listener the update's key and value when the owner holds that key.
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
struct LiteString_1412E09E0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1412E09E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
    ~LiteString_1412E09E0()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// A generated protobuf (2.x) lite message with no fields, 0x38 bytes.
struct Message_1412E09E0
{
    const void* pVtbl;                     // 0x00
    LiteString_1412E09E0 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34

    Message_1412E09E0()
        : pVtbl((const char*)g_000000014170DFC0)
    {
        SharedCtor();
    }
    ~Message_1412E09E0()
    {
        pVtbl = (const char*)g_000000014170DFC0;
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

struct Source_1412E09E0
{
    virtual void Slot0();
    virtual void Fill(void** ppResult, Message_1412E09E0* pMessage);
};

struct SourceRef_1412E09E0
{
    union
    {
        unsigned long long nTagged;
        unsigned char nTag;
    };

    Source_1412E09E0* Get() const
    {
        if (nTag & 1)
            return reinterpret_cast<Source_1412E09E0*>(nTagged & ~1ull);
        return reinterpret_cast<Source_1412E09E0*>(const_cast<SourceRef_1412E09E0*>(this));
    }
};

struct Update_1412E09E0
{
    char unk0x00[0x38];
    unsigned long long nKey;        // 0x38
    void* pValue;                   // 0x40
};
struct Iterator_1412E09E0
{
    void* pNode;                    // 0x00
    void* pBucket;                  // 0x08
    void* pBucketsEnd;              // 0x10
};
struct Items_1412E09E0
{
    Iterator_1412E09E0 sub_00000001412E2A20(unsigned long long nKey);   // 0x00000001412E2A20
};

struct Listener_1412E09E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Notify(unsigned long long nKey, void* pValue);
};

struct Owner_1412E09E0
{
    char aUnknown00[0x28];
    Listener_1412E09E0 tListener;   // 0x28
    char aUnknown30[0x70 - 0x30];
    Items_1412E09E0 tItems;         // 0x68

    void sub_00000001412E09E0(const Update_1412E09E0& tFrom, const SourceRef_1412E09E0& tSource);
};

// 0x00000001412E09E0
void Owner_1412E09E0::sub_00000001412E09E0(const Update_1412E09E0& tFrom, const SourceRef_1412E09E0& tSource)
{
    {
        void* pResult = nullptr;
        Message_1412E09E0 tTemp;
        tSource.Get()->Fill(&pResult, &tTemp);
    }
    unsigned long long nKey = tFrom.nKey;
    Iterator_1412E09E0 tFound = tItems.sub_00000001412E2A20(nKey);
    if (tFound.pNode)
        tListener.Notify(nKey, tFrom.pValue);
}
