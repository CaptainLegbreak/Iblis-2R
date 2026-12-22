// iblis: std:c++17
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Part08_1406D8D40
{
    unsigned long long n08;
    unsigned long long n10;

    __forceinline Part08_1406D8D40(const Part08_1406D8D40& o) : n08(o.n08), n10(o.n10) {}
};
struct Entry_1406D8D40
{
    bool b00;
    Part08_1406D8D40 t08;
    int n18;

    __forceinline Entry_1406D8D40(const Entry_1406D8D40& o) : b00(o.b00), t08(o.t08), n18(o.n18) {}
};

// The container library's element helpers: the vector goes through the allocator's traits, which pick the plain
// constructor and destructor calls by tag.
template <class T, class... Args>
__forceinline T* ConstructAt(T* pPlace, Args&&... tArgs)
{
    return new (static_cast<void*>(std::addressof(*pPlace))) T(std::forward<Args>(tArgs)...);
}
template <class T>
__forceinline void DestroyAt(T* pPlace)
{
    pPlace->~T();
}
struct DefaultConstruct
{
    template <class T, class... Args>
    __forceinline void Construct(T* pPlace, Args&&... tArgs) const
    {
        ConstructAt(pPlace, std::forward<Args>(tArgs)...);
    }
    template <class T>
    __forceinline void Destroy(T* pPlace) const
    {
        DestroyAt(pPlace);
    }
};
template <class Alloc>
struct AllocatorTraits
{
    template <class T, class... Args>
    static __forceinline void ConstructTag(std::true_type, const Alloc& tAlloc, T* pPlace, Args&&... tArgs)
    {
        tAlloc.Construct(pPlace, std::forward<Args>(tArgs)...);
    }
    template <class T, class... Args>
    static __forceinline void Construct(const Alloc& tAlloc, T* pPlace, Args&&... tArgs)
    {
        ConstructTag(std::true_type(), tAlloc, pPlace, std::forward<Args>(tArgs)...);
    }
    template <class T>
    static __forceinline void DestroyTag(std::true_type, const Alloc& tAlloc, T* pPlace)
    {
        tAlloc.Destroy(pPlace);
    }
    template <class T>
    static __forceinline void Destroy(const Alloc& tAlloc, T* pPlace)
    {
        DestroyTag(std::true_type(), tAlloc, pPlace);
    }
};

struct Vector_1406D8D40
{
    Entry_1406D8D40* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_1406D8D40& operator[](unsigned long long n) { return pData[n]; }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_1406D8D40* pNew = (Entry_1406D8D40*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1406D8D40), 0x10);
            Entry_1406D8D40* pOut = pNew;
            Entry_1406D8D40* pEnd = pData + nSize;
            for (Entry_1406D8D40* p = pData; p != pEnd; ++pOut, ++p)
                AllocatorTraits<DefaultConstruct>::Construct(DefaultConstruct(), pOut, std::move(*p));
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_1406D8D40& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x00000001406D8D40
void Vector_1406D8D40::PushBack(const Entry_1406D8D40& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1406D8D40* pTo = pData + nSize;
    if (nIndex < nSize)
        AllocatorTraits<DefaultConstruct>::Construct(DefaultConstruct(), pTo, (*this)[nIndex]);
    else
        AllocatorTraits<DefaultConstruct>::Construct(DefaultConstruct(), pTo, tValue);
    ++nSize;
}
