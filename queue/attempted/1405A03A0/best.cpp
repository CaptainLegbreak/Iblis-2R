#include <string.h>
// std::swap for an entry that holds a weak reference and five plain fields: move-constructs a temporary, then
// move-assigns both ways (each weak_ptr move-assignment drops the weak count it replaces).
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1405A03A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    void DecrementWeak()
    {
        const long nCount = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nCount - 1 == 0)
            DeleteThis();
    }
};

template <class T> struct WeakPtr_1405A03A0
{
    T* pObject;
    RefCount_1405A03A0* pRep;

    WeakPtr_1405A03A0(WeakPtr_1405A03A0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pRep = nullptr;
    }
    ~WeakPtr_1405A03A0()
    {
        if (pRep)
            pRep->DecrementWeak();
    }
    WeakPtr_1405A03A0& operator=(WeakPtr_1405A03A0&& tOther)
    {
        WeakPtr_1405A03A0(static_cast<WeakPtr_1405A03A0&&>(tOther)).Swap(*this);
        return *this;
    }
    void Swap(WeakPtr_1405A03A0& tOther)
    {
        T* pTempObject = pObject;
        pObject = tOther.pObject;
        tOther.pObject = pTempObject;
        RefCount_1405A03A0* pTempRep = pRep;
        pRep = tOther.pRep;
        tOther.pRep = pTempRep;
    }
};

struct Two { int a, b; };
struct Vector3
{
    float a[3];

    Vector3(const Vector3& t) { memcpy(a, t.a, sizeof(*this)); }
    Vector3& operator=(const Vector3& t) { memcpy(a, t.a, sizeof(*this)); return *this; }
};
struct Entry_1405A03A0
{
    WeakPtr_1405A03A0<void> tTarget;        // 0x00
    Two t10;                                // 0x10
    Two t18;                                // 0x18
    Vector3 t20;                            // 0x20
    bool b2C;                               // 0x2C

    Entry_1405A03A0(Entry_1405A03A0&&) = default;
    Entry_1405A03A0& operator=(Entry_1405A03A0&&) = default;
};

// 0x00000001405A03A0
void sub_00000001405A03A0(Entry_1405A03A0& tLeft, Entry_1405A03A0& tRight)
{
    Entry_1405A03A0 tTemp(static_cast<Entry_1405A03A0&&>(tLeft));
    tLeft = static_cast<Entry_1405A03A0&&>(tRight);
    tRight = static_cast<Entry_1405A03A0&&>(tTemp);
}
