typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct _RTL_SRWLOCK
{
    void* Ptr;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Registry_14064ACE0;
struct Control_140BBD210;

extern Registry_14064ACE0* g_0000000141D0B5E0;   // 0x0000000141D0B5E0
extern char g_0000000141D0B5E8[];   // 0x0000000141D0B5E8

void* sub_0000000140BBD990(Control_140BBD210* pControl, size_t nAlign, size_t nSize);   // 0x0000000140BBD990

// A byte vector whose storage comes from the pooled TLSF allocator; bFixed marks storage it does not own.
struct PoolVector_1408521B0
{
    char* pData;                            // 0x00
    size_t nSize;                           // 0x08
    size_t nCapacityWord;                   // 0x10, bits 0-62 capacity, bit 63 set: storage not owned

    PoolVector_1408521B0(PoolVector_1408521B0&& tOther) : pData(0), nSize(0), nCapacityWord(0)
    {
        struct { char* v; } pFirst = { tOther.pData };
        if ((long long)tOther.nCapacityWord >= 0)
        {
            pData = pFirst.v;
            nSize = tOther.nSize;
            nCapacityWord = tOther.nCapacityWord & 0x7FFFFFFFFFFFFFFFull;
            tOther.nCapacityWord &= 0x8000000000000000ull;
            tOther.pData = 0;
            tOther.nSize = 0;
        }
        else
        {
            size_t n = tOther.nSize;
            struct { char* v; } pLast = { pFirst.v + n };
            AcquireSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
            char* pNew = (char*)sub_0000000140BBD990(reinterpret_cast<Control_140BBD210*>(g_0000000141D0B5E0), 1, n);
            ReleaseSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
            pData = pNew;
            nCapacityWord = n & 0x7FFFFFFFFFFFFFFFull;
            struct { char* v; } pOut = { pNew };
            for (struct { char* v; } p = { pFirst.v }; p.v != pLast.v; ++p.v, ++pOut.v)
                *pOut.v = *p.v;
            nSize = n;
        }
    }
};

struct Record_1408521B0
{
    char aHeader[0x40];                     // 0x00
    bool bFirst;                            // 0x40
    bool bSecond;                           // 0x41
    PoolVector_1408521B0 tData;             // 0x48
};

// Move constructor: copies the header and flags and moves the byte vector (copying it when the source does not own
// its storage).
// 0x00000001408521B0
Record_1408521B0* sub_00000001408521B0(Record_1408521B0* pThis, Record_1408521B0* pOther)
{
    return new (pThis) Record_1408521B0(static_cast<Record_1408521B0&&>(*pOther));
}
