// Move-assigns a record: the 0xC0-byte head through its own assignment, the plain fields by copy, and the trailing
// weak reference by taking the other's (leaving it without one) and dropping the weak count of the one it held.
#include <intrin.h>

struct Inner_140533D80 { char aData[0xC0]; };
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct RefCount_14050E2B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct Vec4_14050E2B0 { float x, y, z, w; };
struct Vec2_14050E2B0 { float x, y; };
struct Matrix_14050E2B0 { Vec4_14050E2B0 aRows[4]; };
struct Pair_14050E2B0 { int a, b; };

struct WeakPtr_14050E2B0
{
    void* pObject;
    RefCount_14050E2B0* pRep;

    WeakPtr_14050E2B0& operator=(WeakPtr_14050E2B0&& other)
    {
        RefCount_14050E2B0* pNewRep = other.pRep;
        void* pNewObject = other.pObject;
        other.pRep = nullptr;
        RefCount_14050E2B0* pOld = pRep;
        pObject = pNewObject;
        pRep = pNewRep;
        if (pOld && _InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
            pOld->DeleteThis();
        return *this;
    }
};

struct Record_14050E2B0
{
    Inner_140533D80 tHead;                  // 0x000
    Matrix_14050E2B0 mTransform;            // 0x0C0
    bool b100;                              // 0x100
    Vec2_14050E2B0 v104;                    // 0x104
    int n10C;                               // 0x10C
    Vec2_14050E2B0 v110;                    // 0x110
    int n118;                               // 0x118
    bool b11C;                              // 0x11C
    int n120;                               // 0x120
    Pair_14050E2B0 t124;                    // 0x124
    char pad12C[0x04];
    WeakPtr_14050E2B0 tOwner;               // 0x130

    Record_14050E2B0* sub_000000014050E2B0(Record_14050E2B0* pOther);
};

// 0x000000014050E2B0
Record_14050E2B0* Record_14050E2B0::sub_000000014050E2B0(Record_14050E2B0* pOther)
{
    reinterpret_cast<String_14007A040*>(&tHead)->MoveFrom(*reinterpret_cast<String_14007A040*>(&pOther->tHead));
    mTransform = pOther->mTransform;
    b100 = pOther->b100;
    v104 = pOther->v104;
    n10C = pOther->n10C;
    v110 = pOther->v110;
    n118 = pOther->n118;
    b11C = pOther->b11C;
    n120 = pOther->n120;
    t124 = pOther->t124;
    tOwner = static_cast<WeakPtr_14050E2B0&&>(pOther->tOwner);
    return this;
}
