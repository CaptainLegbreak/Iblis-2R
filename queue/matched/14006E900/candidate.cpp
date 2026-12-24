#include <atomic>
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Record_1404C98C0
{
    unsigned long long nId;                 // 0x00
    char aUnk08[0x2B0 - 0x08];
};

struct RecordArray_1404C98C0
{
    Record_1404C98C0* pRecords;             // 0x00
    unsigned long long nCount;              // 0x08
};
Record_1404C98C0* sub_00000001404C98C0(const RecordArray_1404C98C0* pArray, const unsigned long long* pKey);   // 0x00000001404C98C0

struct View_14006E900
{
    char unk0x00[0x68];
    RecordArray_1404C98C0 tRecords;         // 0x68
};
struct Context_1404D6780
{
    char unk0x00[0x18];
    View_14006E900* p18;                    // 0x18
};
Context_1404D6780* sub_00000001404D6780();   // 0x00000001404D6780

struct Unit;
struct D2UnitStrc;
struct Level_14006E900
{
    char unk0x000[0x1B8];
    unsigned long long nId;                 // 0x1B8
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    Level_14006E900* data;                  // 0x18
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

struct Object_1407B74F0;
void* sub_000000014066B4D0();   // 0x000000014066B4D0
bool sub_00000001407B7480(Object_1407B74F0* pOwner);   // 0x00000001407B7480

struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Queue_14006E900
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};
extern Queue_14006E900* g_0000000141CFB8A0;   // 0x0000000141CFB8A0
extern bool g_0000000141D39C9A;   // 0x0000000141D39C9A
extern long g_0000000141D5BD1C;   // 0x0000000141D5BD1C

struct Lock_14006E900
{
    _RTL_SRWLOCK* pSection;
    explicit Lock_14006E900(_RTL_SRWLOCK* p) : pSection(p) { AcquireSRWLockExclusive(p); }
    ~Lock_14006E900() { ReleaseSRWLockExclusive(pSection); }
};

inline bool HasQueued_14006E900()
{
    Lock_14006E900 tLock(reinterpret_cast<_RTL_SRWLOCK*>(reinterpret_cast<char*>(sub_00000001407EA880()) + 0x25F68));
    return g_0000000141CFB8A0 && g_0000000141CFB8A0->p08;
}

inline bool Ready_14006E900()
{
    View_14006E900* pView = sub_00000001404D6780()->p18;
    Unit* pUnit = sub_000000014006B290(g_PlayerIndex);
    if (pUnit)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(pUnit));
        if (pRoom)
        {
            Level_14006E900* pLevel = pRoom->data;
            Record_1404C98C0* pEnd = pView->tRecords.pRecords + pView->tRecords.nCount;
            Record_1404C98C0* pRecord = sub_00000001404C98C0(&pView->tRecords, &pLevel->nId);
            if (pRecord == pEnd || pLevel->nId < pRecord->nId)
                return false;
        }
    }
    if (sub_00000001407B7480(reinterpret_cast<Object_1407B74F0*>(static_cast<char*>(sub_000000014066B4D0()) + 0x68)))
        return false;
    if (HasQueued_14006E900() || reinterpret_cast<std::atomic<int>&>(g_0000000141D5BD1C) > 0)
        return false;
    return true;
}

// Whether the player's level is loaded and nothing is still queued for it.
// 0x000000014006E900
bool sub_000000014006E900(bool bQuick)
{
    if (bQuick && !reinterpret_cast<std::atomic<bool>&>(g_0000000141D39C9A))
        return true;
    return Ready_14006E900();
}
