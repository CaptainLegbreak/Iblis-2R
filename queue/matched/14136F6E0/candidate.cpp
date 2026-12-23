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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_00000001417FB418[];   // 0x00000001417FB418

// The unknown fields, kept as a string with a 16-byte inline buffer (top bit of the capacity: inline).
struct LiteString_14136F6E0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_14136F6E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
    ~LiteString_14136F6E0()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A generated protobuf (2.x) lite message with no fields, 0x38 bytes.
struct Message_14136F6E0
{
    const void* pVtbl;                     // 0x00
    LiteString_14136F6E0 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34

    Message_14136F6E0()
        : pVtbl((const char*)g_00000001417FB418)
    {
        SharedCtor();
    }
    ~Message_14136F6E0()
    {
        pVtbl = (const char*)g_00000001417FB418;
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

struct Source_14136F6E0
{
    virtual void Slot0();
    virtual void Fill(void** ppResult, Message_14136F6E0* pMessage);
};

struct SourceRef_14136F6E0
{
    union
    {
        unsigned long long nTagged;
        unsigned char nTag;
    };

    Source_14136F6E0* Get() const
    {
        if (nTag & 1)
            return reinterpret_cast<Source_14136F6E0*>(nTagged & ~1ull);
        return reinterpret_cast<Source_14136F6E0*>(const_cast<SourceRef_14136F6E0*>(this));
    }
};

struct Update_14136F6E0
{
    char unk0x00[0x38];
    unsigned long long nKey;        // 0x38
    void* pValue;                   // 0x40
};
struct Iterator_14136F6E0
{
    void* pNode;                    // 0x00
    void* pBucket;                  // 0x08
    void* pBucketsEnd;              // 0x10
};
struct Items_14136F6E0
{
    Iterator_14136F6E0 sub_0000000141371730(unsigned long long nKey);   // 0x0000000141371730
};

struct Listener_14136F6E0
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

struct Owner_14136F6E0
{
    char aUnknown00[0x28];
    Listener_14136F6E0 tListener;   // 0x28
    char aUnknown30[0x68 - 0x30];
    Items_14136F6E0 tItems;         // 0x68

    void sub_000000014136F6E0(const Update_14136F6E0& tFrom, const SourceRef_14136F6E0& tSource);
};

// 0x000000014136F6E0
void Owner_14136F6E0::sub_000000014136F6E0(const Update_14136F6E0& tFrom, const SourceRef_14136F6E0& tSource)
{
    {
        void* pResult = nullptr;
        Message_14136F6E0 tTemp;
        tSource.Get()->Fill(&pResult, &tTemp);
    }
    unsigned long long nKey = tFrom.nKey;
    Iterator_14136F6E0 tFound = tItems.sub_0000000141371730(nKey);
    if (tFound.pNode)
        tListener.Notify(nKey, tFrom.pValue);
}
