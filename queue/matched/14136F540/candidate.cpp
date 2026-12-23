// Asks a source (a tagged pointer: low bit set means it points at the real one) to fill a temporary lite protobuf
// message and discards that message, and tells the listener the update's key when the owner's items accept it.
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
struct LiteString_14136F540
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_14136F540()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
    ~LiteString_14136F540()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A generated protobuf (2.x) lite message with no fields, 0x38 bytes.
struct Message_14136F540
{
    const void* pVtbl;                     // 0x00
    LiteString_14136F540 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34

    Message_14136F540()
        : pVtbl((const char*)g_00000001417FB418)
    {
        SharedCtor();
    }
    ~Message_14136F540()
    {
        pVtbl = (const char*)g_00000001417FB418;
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

struct Source_14136F540
{
    virtual void Slot0();
    virtual void Fill(void** ppResult, Message_14136F540* pMessage);
};

struct SourceRef_14136F540
{
    union
    {
        unsigned long long nTagged;
        unsigned char nTag;
    };

    Source_14136F540* Get() const
    {
        if (nTag & 1)
            return reinterpret_cast<Source_14136F540*>(nTagged & ~1ull);
        return reinterpret_cast<Source_14136F540*>(const_cast<SourceRef_14136F540*>(this));
    }
};

struct Update_14136F540
{
    char unk0x00[0x38];
    void* pKey;                     // 0x38
};
bool sub_0000000141334190(void* pMap, void* pKey);   // 0x0000000141334190
// iblis: differs takes the key as well, which the other unit's wrapper passes through

struct Listener_14136F540
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Notify(void* pItem);
};

struct Owner_14136F540
{
    char aUnknown00[0x28];
    Listener_14136F540 tListener;   // 0x28
    char aUnknown30[0x68 - 0x30];
    char aItems[0x38];              // 0x68

    void sub_000000014136F540(const Update_14136F540& tFrom, const SourceRef_14136F540& tSource);
};

// 0x000000014136F540
void Owner_14136F540::sub_000000014136F540(const Update_14136F540& tFrom, const SourceRef_14136F540& tSource)
{
    {
        void* pResult = nullptr;
        Message_14136F540 tTemp;
        tSource.Get()->Fill(&pResult, &tTemp);
    }
    if (sub_0000000141334190(aItems, tFrom.pKey))
        tListener.Notify(tFrom.pKey);
}
