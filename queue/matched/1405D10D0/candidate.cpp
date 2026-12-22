#include <new>

struct Element_140597540;
class RefCount_0000000140847080;

// A small vector of 0xC0-byte elements with room for four of them inside it.
struct Vector_14057D6D0
{
    Element_140597540* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x300];                    // 0x18

    void Assign(Vector_14057D6D0* pOther);   // 0x000000014057F230

    __forceinline Vector_14057D6D0(Vector_14057D6D0&& tOther)
    {
        nSize = 0;
        pData = (Element_140597540*)aInline;
        nCapacity = 0x8000000000000004ll;
        Assign(&tOther);
    }
};

struct WeakPtr_14057D6D0
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    __forceinline WeakPtr_14057D6D0(WeakPtr_14057D6D0&& tOther)
    {
        pObject = tOther.pObject;
        pRefCount = tOther.pRefCount;
        tOther.pRefCount = nullptr;
    }
};

struct Object_14057D6D0
{
    Vector_14057D6D0 tElements;             // 0x000
    WeakPtr_14057D6D0 tOwner;               // 0x318

    __forceinline Object_14057D6D0(Object_14057D6D0&& tOther)
        : tElements(static_cast<Vector_14057D6D0&&>(tOther.tElements)), tOwner(static_cast<WeakPtr_14057D6D0&&>(tOther.tOwner))
    {
    }
};

void sub_0000000140597240(void* pFirst, void* pLast);   // 0x0000000140597240
// iblis: differs its records are this unit's objects, declared there under another name

// The STL's guard for a half-built range (std::_Uninitialized_backout_al).
struct Backout_1405D10D0
{
    Object_14057D6D0* pFirst;
    Object_14057D6D0* pLast;

    __forceinline Backout_1405D10D0(Object_14057D6D0* p) : pFirst(p), pLast(p) {}
    __forceinline ~Backout_1405D10D0() { sub_0000000140597240(pFirst, pLast); }
    __forceinline void Emplace(Object_14057D6D0& tOther)
    {
        new (pLast) Object_14057D6D0(static_cast<Object_14057D6D0&&>(tOther));
        ++pLast;
    }
    __forceinline Object_14057D6D0* Release()
    {
        pFirst = pLast;
        return pLast;
    }
};

// Moves the objects of [pFirst, pLast) into raw memory at pDest and returns the end of the new range
// (std::uninitialized_move).
// 0x00000001405D10D0
Object_14057D6D0* sub_00000001405D10D0(void* pUnused, Object_14057D6D0* pFirst, Object_14057D6D0* pLast, Object_14057D6D0* pDest)
{
    Backout_1405D10D0 tBackout{pDest};
    for (Object_14057D6D0* p = pFirst; p != pLast; ++p)
        tBackout.Emplace(*p);
    return tBackout.Release();
}
