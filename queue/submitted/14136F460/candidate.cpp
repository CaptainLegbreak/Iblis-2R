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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_00000001417FB418[];   // 0x00000001417FB418

// The unknown fields, kept as a string with a 16-byte inline buffer (top bit of the capacity: inline).
struct LiteString_14136F460
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_14136F460()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
    ~LiteString_14136F460()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A generated protobuf (2.x) lite message with no fields, 0x38 bytes.
struct Message_14136F460
{
    const void* pVtbl;                     // 0x00
    LiteString_14136F460 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34

    Message_14136F460()
        : pVtbl(g_00000001417FB418)
    {
        SharedCtor();
    }
    ~Message_14136F460()
    {
        pVtbl = g_00000001417FB418;
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

struct Source_14136F460
{
    virtual void Slot0();
    virtual void Fill(void** ppResult, Message_14136F460* pMessage);
};

struct SourceRef_14136F460
{
    union
    {
        unsigned long long nTagged;
        unsigned char nTag;
    };

    Source_14136F460* Get() const
    {
        if (nTag & 1)
            return reinterpret_cast<Source_14136F460*>(nTagged & ~1ull);
        return reinterpret_cast<Source_14136F460*>(const_cast<SourceRef_14136F460*>(this));
    }
};

struct Update_14136F460
{
    char unk0x00[0x38];
    unsigned long long nKey;                 // 0x38
};
// The keyed items the owner holds.
void sub_0000000141371FD0(void* pMap, unsigned long long nKey, const Update_14136F460& tFrom);   // 0x0000000141371FD0
struct Map_1413717E0;
void* sub_00000001413717E0(const Map_1413717E0* pMap, unsigned long long nKey);   // 0x00000001413717E0

struct Listener_14136F460
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Notify(void* pItem);
};

struct Owner_14136F460
{
    char aUnknown00[0x28];
    Listener_14136F460 tListener;   // 0x28
    char aUnknown30[0x68 - 0x30];
    char aItems[0x38];              // 0x68

    void sub_000000014136F460(const Update_14136F460& tFrom, const SourceRef_14136F460& tSource);
};

// 0x000000014136F460
void Owner_14136F460::sub_000000014136F460(const Update_14136F460& tFrom, const SourceRef_14136F460& tSource)
{
    {
        void* pResult = nullptr;
        Message_14136F460 tTemp;
        tSource.Get()->Fill(&pResult, &tTemp);
    }
    sub_0000000141371FD0(aItems, tFrom.nKey, tFrom);
    void* pItem = sub_00000001413717E0(reinterpret_cast<Map_1413717E0*>(aItems), tFrom.nKey);
    tListener.Notify(pItem);
}
