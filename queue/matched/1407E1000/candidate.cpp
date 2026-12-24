typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct _RTL_SRWLOCK
{
    void* Ptr;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Registry_1405DB530;
struct Control_140B431C0;

extern Registry_1405DB530* g_0000000141C1C410;   // 0x0000000141C1C410
extern _RTL_SRWLOCK g_0000000141C1C418;   // 0x0000000141C1C418

void* sub_0000000140B43680(Control_140B431C0* pControl, size_t nAlign, size_t nSize);   // 0x0000000140B43680

// A byte vector whose storage comes from the pooled TLSF allocator; bFixed marks storage it does not own.
struct PoolVector_1407E1000
{
    char* pData;                            // 0x00
    size_t nSize;                           // 0x08
    size_t nCapacityWord;                   // 0x10, bits 0-62 capacity, bit 63 set: storage not owned

    PoolVector_1407E1000(PoolVector_1407E1000&& tOther) : pData(0), nSize(0), nCapacityWord(0)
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
            AcquireSRWLockExclusive(&g_0000000141C1C418);
            char* pNew = (char*)sub_0000000140B43680(reinterpret_cast<Control_140B431C0*>(g_0000000141C1C410), 1, n);
            ReleaseSRWLockExclusive(&g_0000000141C1C418);
            pData = pNew;
            nCapacityWord = n & 0x7FFFFFFFFFFFFFFFull;
            struct { char* v; } pOut = { pNew };
            for (struct { char* v; } p = { pFirst.v }; p.v != pLast.v; ++p.v, ++pOut.v)
                *pOut.v = *p.v;
            nSize = n;
        }
    }
};

struct Record_1407E1000
{
    char aHeader[0x40];                     // 0x00
    bool bFirst;                            // 0x40
    bool bSecond;                           // 0x41
    PoolVector_1407E1000 tData;             // 0x48
};

// Move constructor: copies the header and flags and moves the byte vector (copying it when the source does not own
// its storage).
// 0x00000001407E1000
Record_1407E1000* sub_00000001407E1000(Record_1407E1000* pThis, Record_1407E1000* pOther)
{
    return new (pThis) Record_1407E1000(static_cast<Record_1407E1000&&>(*pOther));
}
