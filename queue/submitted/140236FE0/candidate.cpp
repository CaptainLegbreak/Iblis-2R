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
    Holder_140236FE0& operator=(Holder_140236FE0&& tOther)
    {
        Reset(tOther.Release());
        return *this;
    }
};
// A reference that doesn't keep its object.
struct Weak_140236FE0
{
    void* p;                                // 0x00
    RefCount_140236FE0* pCount;             // 0x08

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
    Holder_140236FE0 tInventory;            // 0x90
    Weak_140236FE0 tWeak;                   // 0x98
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
    Ints_140236FE0<10> t18C;                // 0x18C
    unsigned char b1B4;                     // 0x1B4
    char unk0x1B5[0x1];
    unsigned short w1B6;                    // 0x1B6
    unsigned short w1B8;                    // 0x1B8
    unsigned char b1BA;                     // 0x1BA
    unsigned char b1BB;                     // 0x1BB
    unsigned char b1BC;                     // 0x1BC
    unsigned char b1BD;                     // 0x1BD

    D2UnitStrc& operator=(D2UnitStrc&& tOther);   // 0x0000000140236FE0
};

// Moves a unit's contents to another place; the inventory changes hands.
// 0x0000000140236FE0
D2UnitStrc& D2UnitStrc::operator=(D2UnitStrc&& tOther)
{
    dwUnitType = tOther.dwUnitType;
    dwClassId = tOther.dwClassId;
    dwUnitId = tOther.dwUnitId;
    mode = tOther.mode;
    p10 = tOther.p10;
    nAct = tOther.nAct;
    pDrlgAct = tOther.pDrlgAct;
    lSeed = tOther.lSeed;
    nInitSeed = tOther.nInitSeed;
    p38 = tOther.p38;
    p40 = tOther.p40;
    dwSeqFrameCount = tOther.dwSeqFrameCount;
    n4C = tOther.n4C;
    n50 = tOther.n50;
    dwSeqSpeed = tOther.dwSeqSpeed;
    n58 = tOther.n58;
    nCurrentFramePrecise = tOther.nCurrentFramePrecise;
    nPreviousFramePrecise = tOther.nPreviousFramePrecise;
    nFrameCountPrecise = tOther.nFrameCountPrecise;
    nAnimationSpeed = tOther.nAnimationSpeed;
    n6A = tOther.n6A;
    pAnimData = tOther.pAnimData;
    p78Holder = tOther.p78Holder;
    n80 = tOther.n80;
    stats = tOther.stats;
    tInventory = Move(tOther.tInventory);
    tWeak = Move(tOther.tWeak);
    tA8 = tOther.tA8;
    pMessages = tOther.pMessages;
    nOwnerType = tOther.nOwnerType;
    nOwnerId = tOther.nOwnerId;
    nLastAttackerType = tOther.nLastAttackerType;
    nLastAttackerId = tOther.nLastAttackerId;
    pTimer = tOther.pTimer;
    p100 = tOther.p100;
    pCombat = tOther.pCombat;
    dwLastHitClass = tOther.dwLastHitClass;
    t114 = tOther.t114;
    n124 = tOther.n124;
    secondaryFlags = tOther.secondaryFlags;
    dwOwnerGUID = tOther.dwOwnerGUID;
    nNode = tOther.nNode;
    p138 = tOther.p138;
    p140 = tOther.p140;
    p148 = tOther.p148;
    nextUpdate = tOther.nextUpdate;
    pListNext = tOther.pListNext;
    pRoomNext = tOther.pRoomNext;
    p168 = tOther.p168;
    p170 = tOther.p170;
    t178 = tOther.t178;
    n188 = tOther.n188;
    t18C = tOther.t18C;
    b1B4 = tOther.b1B4;
    w1B6 = tOther.w1B6;
    w1B8 = tOther.w1B8;
    b1BA = tOther.b1BA;
    b1BB = tOther.b1BB;
    b1BC = tOther.b1BC;
    b1BD = tOther.b1BD;
    return *this;
}
