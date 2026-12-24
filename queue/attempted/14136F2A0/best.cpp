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

extern void* g_00000001417FB418[];   // 0x00000001417FB418
extern void* g_000000014176C5F0[];   // 0x000000014176C5F0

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
struct Base_14136F460
{
    const void* pVtbl;                     // 0x00

    ~Base_14136F460() { pVtbl = (const char*)g_000000014176C5F0; }
};
struct Message_14136F460 : Base_14136F460
{
    LiteString_14136F460 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34

    Message_14136F460()
    {
        pVtbl = (const char*)g_00000001417FB418;
        SharedCtor();
    }
    ~Message_14136F460()
    {
        pVtbl = (const char*)g_00000001417FB418;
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

struct D2FileTimeStrc { unsigned long dwLowDateTime, dwHighDateTime; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
union ULARGE_INTEGER { struct { unsigned long LowPart, HighPart; }; unsigned long long QuadPart; };
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

struct Entry_14136E3A0
{
    char unk0x00[0x38];
    const void* pName;          // 0x38
};
struct Entries2_14136E3A0
{
    Entry_14136E3A0** ppItems;                      // 0x00
    int nItems;                             // 0x08
};
struct Iterator_14136E3A0
{
    Entry_14136E3A0* const* pp;
    Iterator_14136E3A0(Entry_14136E3A0* const* p) : pp(p) {}
    const Entry_14136E3A0& operator*() const { return **pp; }
    Iterator_14136E3A0& operator++() { ++pp; return *this; }
    bool operator!=(const Iterator_14136E3A0& t) const { return pp != t.pp; }
};
struct Range_14136EBC0
{
    Entry_14136E3A0** ppItems;              // 0x00
    int nItems;                             // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    Iterator_14136E3A0 begin() const { return ppItems; }
    Iterator_14136E3A0 end() const { return ppItems + nItems; }
};
struct Info_14136EBC0
{
    char unk0x00[0x38];
    unsigned long long nKey;                // 0x38
    Range_14136EBC0 tMembers;               // 0x40
    Range_14136EBC0 tEntries;               // 0x58
    bool b70;                               // 0x70
    int n74;                                // 0x74
};
struct Table_14084BAD0;
void sub_0000000141335840(Table_14084BAD0* pThis);   // 0x0000000141335840
struct Map_141349680;
void sub_0000000141349680(Map_141349680* pMap);   // 0x0000000141349680
struct List_14136E3A0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10  negative when the memory is not owned

    ~List_14136E3A0()
    {
        if (nCapacity >= 0)
        {
            void* const p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = nullptr;
        }
    }
};
struct Table_14136E3A0
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18
};
struct Entries_14136E3A0
{
    List_14136E3A0 tOrder;                  // 0x00
    Table_14136E3A0 tByName;                // 0x18

    ~Entries_14136E3A0() { sub_0000000141335840((Table_14084BAD0*)&tByName); }
};
struct Named_141371BB0
{
    List_14136E3A0 tOrder;                  // 0x00
    Table_14136E3A0 tByName;                // 0x18

    ~Named_141371BB0() { sub_0000000141349680((Map_141349680*)&tByName); }
};
struct State_14136EBC0
{
    const void* pVtbl;                      // 0x00
    unsigned long long nKey;                // 0x08
    int n10;                                // 0x10
    bool b14;                               // 0x14
    Entries_14136E3A0 tEntries;             // 0x18
    Named_141371BB0 tMembers;               // 0x50

    State_14136EBC0(const Info_14136EBC0& t);   // 0x000000014136EBC0
};
struct IProvider;
extern IProvider* NewInviteRequest_default_instance_;   // 0x0000000141E108A8
struct Update_14136F2A0
{
    char unk0x00[0x40];
    const Info_14136EBC0* pInfo;            // 0x40
    int nTimeout;                           // 0x48

    const Info_14136EBC0& GetInfo() const { return pInfo ? *pInfo : *((const Update_14136F2A0*)NewInviteRequest_default_instance_)->pInfo; }
};
struct Map_141357D10
{
    void** sub_0000000141357D10(const unsigned long long& nKey);   // 0x0000000141357D10
};
struct Listener_14136F460
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2();
    virtual void OnInvited(const State_14136EBC0& tState, int nTimeout);
};
struct Owner_14136F460
{
    char aUnknown00[0x28];
    Listener_14136F460 tListener;           // 0x28
    char aUnknown30[0xA0 - 0x30];
    Map_141357D10 tDeadlines;               // 0xA0

    void sub_000000014136F2A0(const Update_14136F2A0& tFrom, const SourceRef_14136F460& tSource);
};

// The current time in seconds since 1970.
__forceinline int GetSeconds()
{
    D2FileTimeStrc ft;
    g_0000000141D1CA40(&ft);
    ULARGE_INTEGER stamp;
    stamp.HighPart = ft.dwHighDateTime;
    stamp.LowPart = ft.dwLowDateTime;
    const long long nanos = (long long)(stamp.QuadPart * 100ull + 0x5e6684f4b3960000ull);
    return (int)(nanos / 1000000000ll);
}

// An invitation came in: answers it, remembers when it ends, and tells the listener.
// 0x000000014136F2A0
void Owner_14136F460::sub_000000014136F2A0(const Update_14136F2A0& tFrom, const SourceRef_14136F460& tSource)
{
    {
        void* pResult = nullptr;
        Message_14136F460 tTemp;
        tSource.Get()->Fill(&pResult, &tTemp);
    }
    const int nEnd = GetSeconds() + tFrom.nTimeout;
    (int&)*tDeadlines.sub_0000000141357D10(tFrom.GetInfo().nKey) = nEnd;
    tListener.OnInvited(State_14136EBC0(tFrom.GetInfo()), tFrom.nTimeout);
}
