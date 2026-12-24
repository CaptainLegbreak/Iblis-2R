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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern void* g_000000014170DFC0[];   // 0x000000014170DFC0

// The unknown fields, kept as a string with a 16-byte inline buffer (top bit of the capacity: inline).
struct LiteString_1412E0840
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1412E0840()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
    ~LiteString_1412E0840()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// A generated protobuf (2.x) lite message with no fields, 0x38 bytes.
struct Message_1412E0840
{
    const void* pVtbl;                     // 0x00
    LiteString_1412E0840 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34

    Message_1412E0840()
        : pVtbl((const char*)g_000000014170DFC0)
    {
        SharedCtor();
    }
    ~Message_1412E0840()
    {
        pVtbl = (const char*)g_000000014170DFC0;
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

struct Source_1412E0840
{
    virtual void Slot0();
    virtual void Fill(void** ppResult, Message_1412E0840* pMessage);
};

struct SourceRef_1412E0840
{
    union
    {
        unsigned long long nTagged;
        unsigned char nTag;
    };

    Source_1412E0840* Get() const
    {
        if (nTag & 1)
            return reinterpret_cast<Source_1412E0840*>(nTagged & ~1ull);
        return reinterpret_cast<Source_1412E0840*>(const_cast<SourceRef_1412E0840*>(this));
    }
};

struct Update_1412E0840
{
    char unk0x00[0x38];
    void* pKey;                     // 0x38
};
bool sub_00000001412AD6C0(void* pMap, void* pKey);   // 0x00000001412AD6C0
// iblis: differs takes the key as well, which the other unit's wrapper passes through

struct Listener_1412E0840
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Notify(void* pItem);
};

struct Owner_1412E0840
{
    char aUnknown00[0x28];
    Listener_1412E0840 tListener;   // 0x28
    char aUnknown30[0x70 - 0x30];
    char aItems[0x38];              // 0x68

    void sub_00000001412E0840(const Update_1412E0840& tFrom, const SourceRef_1412E0840& tSource);
};

// 0x00000001412E0840
void Owner_1412E0840::sub_00000001412E0840(const Update_1412E0840& tFrom, const SourceRef_1412E0840& tSource)
{
    {
        void* pResult = nullptr;
        Message_1412E0840 tTemp;
        tSource.Get()->Fill(&pResult, &tTemp);
    }
    if (sub_00000001412AD6C0(aItems, tFrom.pKey))
        tListener.Notify(tFrom.pKey);
}
