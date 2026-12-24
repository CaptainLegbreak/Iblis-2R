#include <new>

struct Element_140528C10;
class RefCount_00000001407D5F40;

// A small vector of 0xC0-byte elements with room for four of them inside it.
struct Vector_14050ECC0
{
    Element_140528C10* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x300];                    // 0x18

    void Assign(Vector_14050ECC0* pOther);   // 0x0000000140510820

    __forceinline Vector_14050ECC0(Vector_14050ECC0&& tOther)
    {
        nSize = 0;
        pData = (Element_140528C10*)aInline;
        nCapacity = 0x8000000000000004ll;
        Assign(&tOther);
    }
};

struct WeakPtr_14050ECC0
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    __forceinline WeakPtr_14050ECC0(WeakPtr_14050ECC0&& tOther)
    {
        pObject = tOther.pObject;
        pRefCount = tOther.pRefCount;
        tOther.pRefCount = nullptr;
    }
};

struct Object_14050ECC0
{
    Vector_14050ECC0 tElements;             // 0x000
    WeakPtr_14050ECC0 tOwner;               // 0x318

    __forceinline Object_14050ECC0(Object_14050ECC0&& tOther)
        : tElements(static_cast<Vector_14050ECC0&&>(tOther.tElements)), tOwner(static_cast<WeakPtr_14050ECC0&&>(tOther.tOwner))
    {
    }
};

void sub_0000000140528910(void* pFirst, void* pLast);   // 0x0000000140528910
// iblis: differs its records are this unit's objects, declared there under another name

// The STL's guard for a half-built range (std::_Uninitialized_backout_al).
struct Backout_140562520
{
    Object_14050ECC0* pFirst;
    Object_14050ECC0* pLast;

    __forceinline Backout_140562520(Object_14050ECC0* p) : pFirst(p), pLast(p) {}
    __forceinline ~Backout_140562520() { sub_0000000140528910(pFirst, pLast); }
    __forceinline void Emplace(Object_14050ECC0& tOther)
    {
        new (pLast) Object_14050ECC0(static_cast<Object_14050ECC0&&>(tOther));
        ++pLast;
    }
    __forceinline Object_14050ECC0* Release()
    {
        pFirst = pLast;
        return pLast;
    }
};

// Moves the objects of [pFirst, pLast) into raw memory at pDest and returns the end of the new range
// (std::uninitialized_move).
// 0x0000000140562520
Object_14050ECC0* sub_0000000140562520(void* pUnused, Object_14050ECC0* pFirst, Object_14050ECC0* pLast, Object_14050ECC0* pDest)
{
    Backout_140562520 tBackout{pDest};
    for (Object_14050ECC0* p = pFirst; p != pLast; ++p)
        tBackout.Emplace(*p);
    return tBackout.Release();
}
