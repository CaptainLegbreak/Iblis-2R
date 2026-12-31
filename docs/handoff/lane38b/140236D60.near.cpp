// iblis: std:c++17
struct Inventory;
void sub_000000014023DFE0(Inventory* tInventory);   // 0x000000014023DFE0

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

template <class T> __forceinline T&& Move(T& t) { return static_cast<T&&>(t); }
template <int N> struct Ints_140236FE0 { int a[N]; };
template <int N> struct Pointers_140236FE0 { void* a[N]; };

// The reference counts of a shared object.
class __declspec(novtable) RefCount_140236FE0
{
public:
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    void ReleaseWeak()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }
};
// The one owner of an inventory.
struct Holder_140236FE0
{
    Inventory* p;                           // 0x00

    Inventory* Release()
    {
        Inventory* pOld = p;
        p = nullptr;
        return pOld;
    }
    void Reset(Inventory* pNew)
    {
        Inventory* pOld = p;
        p = pNew;
        if (pOld)
            sub_000000014023DFE0(pOld);
    }
    Holder_140236FE0() : p(nullptr) {}
    ~Holder_140236FE0()
    {
        if (p)
            sub_000000014023DFE0(p);
    }
    Holder_140236FE0& operator=(Holder_140236FE0&& tOther)
    {
        Reset(tOther.Release());
        return *this;
    }
};
struct Bool { bool b; Bool() : b(false) {} };
struct Flags_140236FE0
{
    Bool b00; int n04, n08, n0C, n10, n14, n18, n1C, n20, n24;
};
// A reference that doesn't keep its object.
struct Weak_140236FE0
{
    void* p; RefCount_140236FE0* pCount; Weak_140236FE0() : p(nullptr), pCount(nullptr) {} 
    Weak_140236FE0(Weak_140236FE0&& tOther) : p(tOther.p), pCount(tOther.pCount) { tOther.pCount = nullptr; }
    ~Weak_140236FE0()
    {
        if (pCount)
            pCount->ReleaseWeak();
    }
    void Swap(Weak_140236FE0& tOther)
    {
        void* pHeld = p;
        p = tOther.p;
        tOther.p = pHeld;
        RefCount_140236FE0* pHeldCount = pCount;
        pCount = tOther.pCount;
        tOther.pCount = pHeldCount;
    }
    Weak_140236FE0& operator=(Weak_140236FE0&& tOther)
    {
        Weak_140236FE0(Move(tOther)).Swap(*this);
        return *this;
    }
};

// The class of a unit, under the names that its kinds have for it; the copy goes through both.
union ClassId_140236FE0
{
    int nClass;
    int nPlayerClass;

    void operator=(const ClassId_140236FE0& t)
    {
        nClass = t.nClass;
        nPlayerClass = t.nPlayerClass;
    }
};
// The same for what a unit is doing.
union Mode_140236FE0
{
    int nPlayerMode;
    int nMonsterMode;
    int nObjectMode;
    int nMissileMode;
    int nItemMode;

    void operator=(const Mode_140236FE0& t)
    {
        nPlayerMode = t.nPlayerMode;
        nMonsterMode = t.nMonsterMode;
        nObjectMode = t.nObjectMode;
        nMissileMode = t.nMissileMode;
        nItemMode = t.nItemMode;
    }
};
struct Links_140236FE0
{
    Holder_140236FE0 tInventory;            // 0x00
    Weak_140236FE0 tWeak;                   // 0x08
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    ClassId_140236FE0 dwClassId;            // 0x04
    int dwUnitId;                           // 0x08
    Mode_140236FE0 mode;                    // 0x0C
    void* p10;                              // 0x10
    unsigned char nAct;                     // 0x18
    char unk0x19[0x7];
    void* pDrlgAct;                         // 0x20
    long long lSeed;                        // 0x28
    int nInitSeed;                          // 0x30
    char unk0x34[0x4];
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    int dwSeqFrameCount;                    // 0x48
    int n4C;                                // 0x4C
    int n50;                                // 0x50
    int dwSeqSpeed;                         // 0x54
    int n58;                                // 0x58
    int nCurrentFramePrecise;               // 0x5C
    int nPreviousFramePrecise;              // 0x60
    int nFrameCountPrecise;                 // 0x64
    unsigned short nAnimationSpeed;         // 0x68
    unsigned char n6A;                      // 0x6A
    char unk0x6B[0x5];
    void* pAnimData;                        // 0x70
    void* p78Holder;                        // 0x78
    int n80;                                // 0x80
    char unk0x84[0x4];
    void* stats;                            // 0x88
    Links_140236FE0 tLinks;                 // 0x90
    Pointers_140236FE0<7> tA8;              // 0xA8
    void* pMessages;                        // 0xE0
    int nOwnerType;                         // 0xE8
    int nOwnerId;                           // 0xEC
    int nLastAttackerType;                  // 0xF0
    int nLastAttackerId;                    // 0xF4
    void* pTimer;                           // 0xF8
    void* p100;                             // 0x100
    void* pCombat;                          // 0x108
    int dwLastHitClass;                     // 0x110
    Ints_140236FE0<4> t114;                 // 0x114
    int n124;                               // 0x124
    int secondaryFlags;                     // 0x128
    int dwOwnerGUID;                        // 0x12C
    int nNode;                              // 0x130
    char unk0x134[0x4];
    void* p138;                             // 0x138
    void* p140;                             // 0x140
    void* p148;                             // 0x148
    void* nextUpdate;                       // 0x150
    void* pListNext;                        // 0x158
    void* pRoomNext;                        // 0x160
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    Pointers_140236FE0<2> t178;             // 0x178
    int n188;                               // 0x188
    Flags_140236FE0 t18C;                   // 0x18C
    unsigned char b1B4;                     // 0x1B4
    unsigned short w1B6;                    // 0x1B6
    unsigned short w1B8;                    // 0x1B8
    unsigned char b1BA;                     // 0x1BA
    unsigned char b1BB;                     // 0x1BB
    unsigned char b1BC;                     // 0x1BC
    unsigned char b1BD;                     // 0x1BD

    __declspec(noalias) D2UnitStrc& operator=(D2UnitStrc&& tOther);   // 0x0000000140236FE0
};

// What a monster has besides its unit.
#pragma pack(push, 4)
struct In { long long n; In() : n(0) {} };
struct Out1 { In t; };
struct A2 { int a[2] = {}; };
struct A4 { int a[4] = {}; };
struct OA4 { A4 t; };
struct Ptr2 { long long a, b; Ptr2() : a(0), b(0) {} };
struct OPtr2 { Ptr2 t; };
struct Wide { long long a, b; Wide() : a(0), b(0) {} };
struct Out2 { Wide t; };
struct Out3 { In a, b; };
struct Wide2 { long long a = 0, b = 0; };
struct Wide3 { long long a, b; };
struct D2MonsterDataStrc
{
    char a00[0x2C];                         // 0x00
    int n2C = -1;                           // 0x2C
    char a30[0x4A];                         // 0x30
    int n7C = 0;                            // 0x7C
    char a80[1];                            // 0x80
    int n84 = 0;                            // 0x84
    char a88[2];                            // 0x88
    Out3 t8C;
    int n9C, nA0, nA4, nA8, nAC;
};
#pragma pack(pop)

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
#include <new>
struct sub_0000000140B4D810_Object;
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60
extern sub_0000000140B4D810_Object g_0000000141D25F00;   // 0x0000000141D25F00
extern sub_0000000140B4D810_Object g_0000000141D25FA0;   // 0x0000000141D25FA0
extern _RTL_SRWLOCK g_0000000141D25F98;   // 0x0000000141D25F98
extern _RTL_SRWLOCK g_0000000141D26038;   // 0x0000000141D26038

inline void* AllocateUnit()
{
    AcquireSRWLockExclusive(&g_0000000141D25F98);
    void* const p = sub_0000000140B4DC60(&g_0000000141D25F00);
    ReleaseSRWLockExclusive(&g_0000000141D25F98);
    return p;
}
inline void* AllocateMonster()
{
    AcquireSRWLockExclusive(&g_0000000141D26038);
    void* const p = sub_0000000140B4DC60(&g_0000000141D25FA0);
    ReleaseSRWLockExclusive(&g_0000000141D26038);
    return p;
}

inline void Clear(D2UnitStrc* p) { *p = D2UnitStrc{}; }
inline void Clear(D2MonsterDataStrc* p) { *p = D2MonsterDataStrc{}; }
inline D2UnitStrc* Construct(D2UnitStrc* p) { return new (p) D2UnitStrc(); }
inline D2UnitStrc* NewUnit()
{
    void* const pMemory = AllocateUnit();
    memset(pMemory, 0, sizeof(D2UnitStrc));
    D2UnitStrc* const pUnit = new (pMemory) D2UnitStrc;
    Clear(pUnit);
    return pUnit;
}
inline D2MonsterDataStrc* NewMonster()
{
    D2MonsterDataStrc* const pData = new (AllocateMonster()) D2MonsterDataStrc{ };
    Clear(pData);
    return pData;
}

typedef D2MonsterDataStrc T;
extern "C" void* memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(memcpy)
inline void Assign(T& a, T&& b) { a = static_cast<T&&>(b); }
inline void Init(T& a) { new (&a) T{ }; }

// Makes an empty unit of a type; a monster gets its data too.
// 0x0000000140236D60
D2UnitStrc* sub_0000000140236D60(bool bClient, int nType)
{
    D2UnitStrc* const pUnit = NewUnit();
    pUnit->dwUnitType = nType;
    if (nType == 1)
    {
        T* const p = new (AllocateMonster()) T{ };
        pUnit->p10 = p;
        Assign(*p, T{ });
    }
    pUnit->dwOwnerGUID = -1;
    pUnit->b1BD = bClient;
    return pUnit;
}
