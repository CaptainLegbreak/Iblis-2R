extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct CriticalSection_1410F8820 { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection_1410F8820* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection_1410F8820* pSection);

extern void* g_00000001417D2E00[];   // 0x00000001417D2E00
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct UnknownFieldSet_1410F8820
{
    void* pFields;
    UnknownFieldSet_1410F8820() : pFields(nullptr) {}
    ~UnknownFieldSet_1410F8820() { sub_0000000140A7CCF0(this); }
};

// A generated protobuf (2.x) entity id: two fixed64 fields, high and low.
struct EntityId_1410F8820
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_1410F8820 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    unsigned long long nHigh;                  // 0x18
    unsigned long long nLow;                   // 0x20

    EntityId_1410F8820()
        : pVtbl(g_00000001417D2E00)
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        nHigh = 0;
        nLow = 0;
    }
    ~EntityId_1410F8820() { pVtbl = g_00000001417D2E00; }
    void set_high(unsigned long long nValue) { aHasBits[0] |= 1; nHigh = nValue; }
    void set_low(unsigned long long nValue) { aHasBits[0] |= 2; nLow = nValue; }
};

struct Entry_1410F8820
{
    char unk0x00[0x18];
    unsigned long long nId;                    // 0x18
    char unk0x20[0x18];
};

struct Request_1410F8820
{
    char unk0x00[0x18];
    unsigned int nId;                          // 0x18
};

struct Owner_1410F8820
{
    char unk0x00[0x78];
    Entry_1410F8820* pEntries;                 // 0x78
    unsigned long long nEntries;               // 0x80
    unsigned long long nCapacity;              // 0x88
    CriticalSection_1410F8820 tLock;           // 0x90

    struct Iterator
    {
        Entry_1410F8820* p;
        bool operator!=(const Iterator& o) const { return p != o.p; }
        Iterator& operator++() { ++p; return *this; }
        Entry_1410F8820& operator*() const { return *p; }
    };
    Iterator begin() { return Iterator{ pEntries }; }
    Iterator end() { return Iterator{ pEntries + nEntries }; }
};

struct LockGuard_1410F8820
{
    CriticalSection_1410F8820* pSection;
    explicit LockGuard_1410F8820(CriticalSection_1410F8820* p) : pSection(p) { EnterCriticalSection(p); }
    ~LockGuard_1410F8820() { LeaveCriticalSection(pSection); }
};

inline Entry_1410F8820* Find(Entry_1410F8820* pFirst, Entry_1410F8820* pLast, unsigned long long nId)
{
    for (; pFirst != pLast; ++pFirst)
        if (pFirst->nId == nId)
            break;
    return pFirst;
}

template <class It>
inline It FindId(It first, It last, unsigned long long nId)
{
    for (; first != last; ++first)
        if ((*first).nId == nId)
            break;
    return first;
}

// Whether an entry with the request's id is listed.
// 0x00000001410F8820
bool sub_00000001410F8820(Owner_1410F8820* pThis, const Request_1410F8820* pRequest)
{
    unsigned int nId = pRequest->nId;
    EntityId_1410F8820 tId;
    tId.set_high(0x0100000000000000ull);
    tId.set_low(nId);
    EnterCriticalSection(&pThis->tLock);
    Owner_1410F8820::Iterator it = FindId(pThis->begin(), pThis->end(), nId);
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder_bFound { bool value; };
    Holder_bFound t_bFound;
    t_bFound.value = it != pThis->end(); bool& bFound = t_bFound.value;
    LeaveCriticalSection(&pThis->tLock);
    return bFound;
}
