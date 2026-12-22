#include <atomic>
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Record_140538160
{
    unsigned long long nId;                 // 0x00
    char aUnk08[0x2B0 - 0x08];
};

struct RecordArray_140538160
{
    Record_140538160* pRecords;             // 0x00
    unsigned long long nCount;              // 0x08
};
Record_140538160* sub_0000000140538160(const RecordArray_140538160* pArray, const unsigned long long* pKey);   // 0x0000000140538160

struct View_140078840
{
    char unk0x00[0x68];
    RecordArray_140538160 tRecords;         // 0x68
};
struct Context_140544FD0
{
    char unk0x00[0x18];
    View_140078840* p18;                    // 0x18
};
Context_140544FD0* sub_0000000140544FD0();   // 0x0000000140544FD0

struct Unit;
struct D2UnitStrc;
struct Level_140078840
{
    char unk0x000[0x1B8];
    unsigned long long nId;                 // 0x1B8
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    Level_140078840* data;                  // 0x18
};
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0

struct Object_1408285F0;
void* sub_00000001406DB100();   // 0x00000001406DB100
bool sub_0000000140828580(Object_1408285F0* pOwner);   // 0x0000000140828580

struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30

struct Queue_140078840
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};
extern Queue_140078840* g_0000000141DEAAA8;   // 0x0000000141DEAAA8
extern bool g_0000000141E28F1A;   // 0x0000000141E28F1A
extern long g_0000000141E4AFCC;   // 0x0000000141E4AFCC

struct Lock_140078840
{
    _RTL_SRWLOCK* pSection;
    explicit Lock_140078840(_RTL_SRWLOCK* p) : pSection(p) { AcquireSRWLockExclusive(p); }
    ~Lock_140078840() { ReleaseSRWLockExclusive(pSection); }
};

inline bool HasQueued_140078840()
{
    Lock_140078840 tLock(reinterpret_cast<_RTL_SRWLOCK*>(reinterpret_cast<char*>(sub_000000014085BA30()) + 0x25F78));
    return g_0000000141DEAAA8 && g_0000000141DEAAA8->p08;
}

inline bool Ready_140078840()
{
    View_140078840* pView = sub_0000000140544FD0()->p18;
    Unit* pUnit = sub_0000000140073B10(g_PlayerIndex);
    if (pUnit)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(pUnit));
        if (pRoom)
        {
            Level_140078840* pLevel = pRoom->data;
            Record_140538160* pEnd = pView->tRecords.pRecords + pView->tRecords.nCount;
            Record_140538160* pRecord = sub_0000000140538160(&pView->tRecords, &pLevel->nId);
            if (pRecord == pEnd || pLevel->nId < pRecord->nId)
                return false;
        }
    }
    if (sub_0000000140828580(reinterpret_cast<Object_1408285F0*>(static_cast<char*>(sub_00000001406DB100()) + 0x68)))
        return false;
    if (HasQueued_140078840() || reinterpret_cast<std::atomic<int>&>(g_0000000141E4AFCC) > 0)
        return false;
    return true;
}

// Whether the player's level is loaded and nothing is still queued for it.
// 0x0000000140078840
bool sub_0000000140078840(bool bQuick)
{
    if (bQuick && !reinterpret_cast<std::atomic<bool>&>(g_0000000141E28F1A))
        return true;
    return Ready_140078840();
}
