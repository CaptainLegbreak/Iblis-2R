// Asks a source (a tagged pointer: low bit set means it points at the real one) to fill a temporary lite protobuf
// message, discards that message, copies the given message into the member at 0x60 (Clear, then MergeFrom) and
// notifies the member at 0x30.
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
struct LiteString_14136CC40
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_14136CC40()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
    ~LiteString_14136CC40()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A generated protobuf (2.x) lite message with no fields, 0x38 bytes.
struct Message_14136CC40
{
    const void* pVtbl;                     // 0x00
    LiteString_14136CC40 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34

    Message_14136CC40()
        : pVtbl((const char*)g_00000001417FB418)
    {
        SharedCtor();
    }
    ~Message_14136CC40()
    {
        pVtbl = (const char*)g_00000001417FB418;
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

struct Source_14136CC40
{
    virtual void Slot0();
    virtual void Fill(void** ppResult, Message_14136CC40* pMessage);
};

struct SourceRef_14136CC40
{
    union
    {
        unsigned long long nTagged;
        unsigned char nTag;
    };

    Source_14136CC40* Get() const
    {
        if (nTag & 1)
            return reinterpret_cast<Source_14136CC40*>(nTagged & ~1ull);
        return reinterpret_cast<Source_14136CC40*>(const_cast<SourceRef_14136CC40*>(this));
    }
};

struct Message_1413FF520
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void MergeFrom(const Message_1413FF520& from);   // 0x00000001413FF520

    void CopyFrom(const Message_1413FF520& from)
    {
        if (&from == this)
            return;
        Clear();
        MergeFrom(from);
    }
};

struct Listener_14136CC40
{
    virtual void Slot0();
    virtual void Notify();
};

struct Owner_14136CC40
{
    char aUnknown00[0x30];
    Listener_14136CC40 tListener;   // 0x30
    char aUnknown38[0x60 - 0x38];
    Message_1413FF520 tMessage;     // 0x60

    void sub_000000014136CC40(const Message_1413FF520& tFrom, const SourceRef_14136CC40& tSource);
};

// 0x000000014136CC40
void Owner_14136CC40::sub_000000014136CC40(const Message_1413FF520& tFrom, const SourceRef_14136CC40& tSource)
{
    {
        void* pResult = nullptr;
        Message_14136CC40 tTemp;
        tSource.Get()->Fill(&pResult, &tTemp);
    }
    tMessage.CopyFrom(tFrom);
    tListener.Notify();
}
