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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern void* g_000000014170DFC0[];   // 0x000000014170DFC0

// The unknown fields, kept as a string with a 16-byte inline buffer (top bit of the capacity: inline).
struct LiteString_1412DE220
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1412DE220()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
    ~LiteString_1412DE220()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// A generated protobuf (2.x) lite message with no fields, 0x38 bytes.
struct Message_1412DE220
{
    const void* pVtbl;                     // 0x00
    LiteString_1412DE220 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34

    Message_1412DE220()
        : pVtbl((const char*)g_000000014170DFC0)
    {
        SharedCtor();
    }
    ~Message_1412DE220()
    {
        pVtbl = (const char*)g_000000014170DFC0;
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

struct Source_1412DE220
{
    virtual void Slot0();
    virtual void Fill(void** ppResult, Message_1412DE220* pMessage);
};

struct SourceRef_1412DE220
{
    union
    {
        unsigned long long nTagged;
        unsigned char nTag;
    };

    Source_1412DE220* Get() const
    {
        if (nTag & 1)
            return reinterpret_cast<Source_1412DE220*>(nTagged & ~1ull);
        return reinterpret_cast<Source_1412DE220*>(const_cast<SourceRef_1412DE220*>(this));
    }
};

struct Message_141370720
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void MergeFrom(const Message_141370720& from);   // 0x0000000141370720

    void CopyFrom(const Message_141370720& from)
    {
        if (&from == this)
            return;
        Clear();
        MergeFrom(from);
    }
};

struct Listener_1412DE220
{
    virtual void Slot0();
    virtual void Notify();
};

struct Owner_1412DE220
{
    char aUnknown00[0x30];
    Listener_1412DE220 tListener;   // 0x30
    char aUnknown38[0x68 - 0x38];
    Message_141370720 tMessage;     // 0x60

    void sub_00000001412DE220(const Message_141370720& tFrom, const SourceRef_1412DE220& tSource);
};

// 0x00000001412DE220
void Owner_1412DE220::sub_00000001412DE220(const Message_141370720& tFrom, const SourceRef_1412DE220& tSource)
{
    {
        void* pResult = nullptr;
        Message_1412DE220 tTemp;
        tSource.Get()->Fill(&pResult, &tTemp);
    }
    tMessage.CopyFrom(tFrom);
    tListener.Notify();
}
