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
extern void* g_000000014167F0C8[];   // 0x000000014167F0C8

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
struct Base_1412E0760
{
    const void* pVtbl;                     // 0x00

    ~Base_1412E0760() { pVtbl = (const char*)g_000000014167F0C8; }
};
struct Message_1412E0760 : Base_1412E0760
{
    LiteString_1412E0760 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34

    Message_1412E0760()
    {
        pVtbl = (const char*)g_000000014170DFC0;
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

struct D2FileTimeStrc { unsigned long dwLowDateTime, dwHighDateTime; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
union ULARGE_INTEGER { struct { unsigned long LowPart, HighPart; }; unsigned long long QuadPart; };
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

struct Entry_1412DF650
{
    char unk0x00[0x38];
    const void* pName;          // 0x38
};
struct Entries2_1412DF650
{
    Entry_1412DF650** ppItems;                      // 0x00
    int nItems;                             // 0x08
};
struct Iterator_1412DF650
{
    Entry_1412DF650* const* pp;
    Iterator_1412DF650(Entry_1412DF650* const* p) : pp(p) {}
    const Entry_1412DF650& operator*() const { return **pp; }
    Iterator_1412DF650& operator++() { ++pp; return *this; }
    bool operator!=(const Iterator_1412DF650& t) const { return pp != t.pp; }
};
struct Range_1412DFEC0
{
    Entry_1412DF650** ppItems;              // 0x00
    int nItems;                             // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    Iterator_1412DF650 begin() const { return ppItems; }
    Iterator_1412DF650 end() const { return ppItems + nItems; }
};
struct Info_1412DFEC0
{
    char unk0x00[0x38];
    unsigned long long nKey;                // 0x38
    Range_1412DFEC0 tMembers;               // 0x40
    Range_1412DFEC0 tEntries;               // 0x58
    bool b70;                               // 0x70
    int n74;                                // 0x74
};
struct Table_1407DA990;
void sub_00000001412AEDC0(Table_1407DA990* pThis);   // 0x00000001412AEDC0
struct Map_1412C28A0;
void sub_00000001412C28A0(Map_1412C28A0* pMap);   // 0x00000001412C28A0
struct List_1412DF650
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10  negative when the memory is not owned

    ~List_1412DF650()
    {
        if (nCapacity >= 0)
        {
            void* const p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = nullptr;
        }
    }
};
struct Table_1412DF650
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18
};
struct Entries_1412DF650
{
    List_1412DF650 tOrder;                  // 0x00
    Table_1412DF650 tByName;                // 0x18

    ~Entries_1412DF650() { sub_00000001412AEDC0((Table_1407DA990*)&tByName); }
};
struct Named_1412E2EA0
{
    List_1412DF650 tOrder;                  // 0x00
    Table_1412DF650 tByName;                // 0x18

    ~Named_1412E2EA0() { sub_00000001412C28A0((Map_1412C28A0*)&tByName); }
};
struct State_1412DFEC0
{
    const void* pVtbl;                      // 0x00
    unsigned long long nKey;                // 0x08
    int n10;                                // 0x10
    bool b14;                               // 0x14
    Entries_1412DF650 tEntries;             // 0x18
    Named_1412E2EA0 tMembers;               // 0x50

    State_1412DFEC0(const Info_1412DFEC0& t);   // 0x00000001412DFEC0
};
struct IProvider;
extern IProvider* NewInviteRequest_default_instance_;   // 0x0000000141D21698
struct Update_1412E05A0
{
    char unk0x00[0x40];
    const Info_1412DFEC0* pInfo;            // 0x40
    int nTimeout;                           // 0x48

    const Info_1412DFEC0& GetInfo() const { return pInfo ? *pInfo : *((const Update_1412E05A0*)NewInviteRequest_default_instance_)->pInfo; }
};
struct Map_1412CC7B0
{
    void** sub_00000001412CC7B0(const unsigned long long& nKey);   // 0x00000001412CC7B0
};
struct Listener_1412E0760
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2();
    virtual void OnInvited(const State_1412DFEC0& tState, int nTimeout);
};
struct Owner_1412E0760
{
    char aUnknown00[0x28];
    Listener_1412E0760 tListener;           // 0x28
    char aUnknown30[0xA0 - 0x30];
    Map_1412CC7B0 tDeadlines;               // 0xA0

    void sub_00000001412E05A0(const Update_1412E05A0& tFrom, const SourceRef_1412E0760& tSource);
};

// The current time in seconds since 1970.
__forceinline int GetSeconds()
{
    D2FileTimeStrc ft;
    g_0000000141C2D868(&ft);
    ULARGE_INTEGER stamp;
    stamp.HighPart = ft.dwHighDateTime;
    stamp.LowPart = ft.dwLowDateTime;
    const long long nanos = (long long)(stamp.QuadPart * 100ull + 0x5e6684f4b3960000ull);
    return (int)(nanos / 1000000000ll);
}

// An invitation came in: answers it, remembers when it ends, and tells the listener.
// 0x00000001412E05A0
void Owner_1412E0760::sub_00000001412E05A0(const Update_1412E05A0& tFrom, const SourceRef_1412E0760& tSource)
{
    {
        void* pResult = nullptr;
        Message_1412E0760 tTemp;
        tSource.Get()->Fill(&pResult, &tTemp);
    }
    const int nEnd = GetSeconds() + tFrom.nTimeout;
    (int&)*tDeadlines.sub_00000001412CC7B0(tFrom.GetInfo().nKey) = nEnd;
    tListener.OnInvited(State_1412DFEC0(tFrom.GetInfo()), tFrom.nTimeout);
}
