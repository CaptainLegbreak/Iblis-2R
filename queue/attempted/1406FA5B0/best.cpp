// iblis: std:c++17
// EnTT: basic_view<Component>::each with the visitor that copies a component from one registry to another: each entity
// is looked up in the source-to-target list, starting from the last hit, and its component is added to the target.
#include <new>
#include <tuple>
#include <utility>

struct Component_1406FA5B0
{
    unsigned char aData[0x290];
};

struct Component_1406FA5B0;
void sub_00000001406FC690(Component_1406FA5B0* pTo, const Component_1406FA5B0* pFrom);   // 0x00000001406FC690
void* sub_00000001406FD390(void* pVector, void* pWhere, const void* pValue);   // 0x00000001406FD390
struct SparseSet_1405394F0;
void sub_00000001405394F0(SparseSet_1405394F0* pSet, unsigned int nEntity);   // 0x00000001405394F0
struct Registry_1405922D0;
struct Pool_1405922D0;
Pool_1405922D0& sub_000000014058D580(Registry_1405922D0* pRegistry);   // 0x000000014058D580

template <typename T>
struct Vector_1406FA5B0
{
    T* pBegin;                      // 0x00
    T* pEnd;                        // 0x08
    T* pCapacity;                   // 0x10

    unsigned long long size() const { return (unsigned long long)(pEnd - pBegin); }
    const T& operator[](unsigned long long nPos) const { return pBegin[nPos]; }
    T& operator[](unsigned long long nPos) { return pBegin[nPos]; }
};

template <typename T>
struct Iterator_1406FA5B0
{
    const Vector_1406FA5B0<T>* packed;
    long long index;

    Iterator_1406FA5B0(const Vector_1406FA5B0<T>& ref, const long long idx) noexcept : packed{ &ref }, index{ idx } {}
    Iterator_1406FA5B0() noexcept = default;

    Iterator_1406FA5B0& operator++() noexcept { return --index, *this; }
    bool operator==(const Iterator_1406FA5B0& other) const noexcept { return other.index == index; }
    const T* operator->() const
    {
        const auto pos = (unsigned long long)(index - 1u);
        return &(*packed)[pos];
    }
    const T& operator*() const { return *operator->(); }
};

struct Registry_1406FA5B0;
struct Delegate_1406FA5B0
{
    void (*fn)(void* pData, Registry_1406FA5B0& owner, unsigned int nEntity);   // 0x00
    void* pData;                                                                // 0x08

    void operator()(Registry_1406FA5B0& owner, unsigned int nEntity) const { return fn(pData, owner, nEntity); }
};

struct SparseSet_1406FA5B0
{
    void* pVtbl;                                    // 0x00
    void* aSparse[3];                               // 0x08
    Vector_1406FA5B0<unsigned int> packed;          // 0x20

    unsigned long long size() const { return packed.size(); }
    Iterator_1406FA5B0<unsigned int> begin() const { return { packed, (long long)packed.size() }; }
    Iterator_1406FA5B0<unsigned int> end() const { return { packed, 0 }; }
};
struct Pool_1406FA5B0 : SparseSet_1406FA5B0
{
    Vector_1406FA5B0<Component_1406FA5B0> instances;   // 0x38
    Vector_1406FA5B0<Delegate_1406FA5B0> construction; // 0x50

    Iterator_1406FA5B0<Component_1406FA5B0> begin() const
    {
        const long long pos = SparseSet_1406FA5B0::size();
        return { instances, pos };
    }
    Iterator_1406FA5B0<Component_1406FA5B0> end() const { return { instances, 0 }; }

    void emplace(Registry_1406FA5B0& owner, const unsigned int entity, const Component_1406FA5B0& value)
    {
        if (instances.pEnd != instances.pCapacity)
        {
            sub_00000001406FC690(instances.pEnd, &value);
            ++instances.pEnd;
        }
        else
            sub_00000001406FD390(&instances, instances.pEnd, &value);
        sub_00000001405394F0(reinterpret_cast<SparseSet_1405394F0*>(this), entity);
        for (const Delegate_1406FA5B0 *it = construction.pBegin, *pLast = construction.pEnd; it != pLast; ++it)
            (*it)(owner, entity);
    }
};

struct Registry_1406FA5B0
{
    void emplace(const unsigned int entity, const Component_1406FA5B0& value)
    {
        reinterpret_cast<Pool_1406FA5B0&>(sub_000000014058D580(reinterpret_cast<Registry_1405922D0*>(this))).emplace(*this, entity, value);
    }
};

struct Entry_1406FA5B0
{
    unsigned int nSource;           // 0x00
    unsigned int nTarget;           // 0x04
};
struct Copier_1406FA5B0
{
    void* pSource;                      // 0x00
    Registry_1406FA5B0* pTarget;        // 0x08
    Entry_1406FA5B0* pEntries;          // 0x10
    unsigned long long nEntries;        // 0x18

    Entry_1406FA5B0* begin() { return pEntries; }
    Entry_1406FA5B0* end() { return pEntries + nEntries; }
    static Entry_1406FA5B0* Scan(Entry_1406FA5B0* it, Entry_1406FA5B0* pLast, unsigned int nEntity)
    {
        for (; it != pLast; ++it)
            if (it->nSource == nEntity)
                break;
        return it;
    }
    Entry_1406FA5B0* Find(unsigned int nEntity, Entry_1406FA5B0* pHint)
    {
        Entry_1406FA5B0* it = Scan(pHint, end(), nEntity);
        if (it != end())
            return it;
        it = Scan(begin(), pHint, nEntity);
        return it != pHint ? it : end();
    }
};
struct Visitor_1406FA5B0
{
    Copier_1406FA5B0* pCopier;          // 0x00
    Entry_1406FA5B0*& pHint;            // 0x08

    void operator()(const unsigned int entity, const Component_1406FA5B0& value) const
    {
        Entry_1406FA5B0* it = pCopier->Find(entity, pHint);
        if (it != pCopier->end())
        {
            pCopier->pTarget->emplace(it->nTarget, value);
            pHint = it;
        }
    }
};

struct IterableIterator_1406FA5B0
{
    using Entities = Iterator_1406FA5B0<unsigned int>;
    using Values = Iterator_1406FA5B0<Component_1406FA5B0>;

    IterableIterator_1406FA5B0() noexcept : IterableIterator_1406FA5B0{ Entities{}, Values{} } {}
    IterableIterator_1406FA5B0(Entities a, Values b) noexcept : it{ a, b } {}

    IterableIterator_1406FA5B0& operator++() noexcept { return (++std::get<Entities>(it), ++std::get<Values>(it)), *this; }
    std::tuple<unsigned int, const Component_1406FA5B0&> operator*() const noexcept
    {
        return { *std::get<Entities>(it), *std::get<Values>(it) };
    }
    bool operator==(const IterableIterator_1406FA5B0& other) const noexcept { return std::get<0>(other.it) == std::get<0>(it); }
    bool operator!=(const IterableIterator_1406FA5B0& other) const noexcept { return !(*this == other); }

private:
    std::tuple<Entities, Values> it;
};
struct Iterable_1406FA5B0
{
    Pool_1406FA5B0* const pool;

    IterableIterator_1406FA5B0 begin() const noexcept
    {
        return pool ? IterableIterator_1406FA5B0{ pool->SparseSet_1406FA5B0::begin(), pool->begin() } : IterableIterator_1406FA5B0{};
    }
    IterableIterator_1406FA5B0 end() const noexcept
    {
        return pool ? IterableIterator_1406FA5B0{ pool->SparseSet_1406FA5B0::end(), pool->end() } : IterableIterator_1406FA5B0{};
    }
};

struct View_1406FA5B0
{
    Pool_1406FA5B0* const pool;         // 0x00

    Iterable_1406FA5B0 each() const noexcept { return Iterable_1406FA5B0{ pool }; }
    void Each(Visitor_1406FA5B0 func) const;
};

// 0x00000001406FA5B0
void View_1406FA5B0::Each(Visitor_1406FA5B0 func) const
{
    for (const auto pack : each())
        std::apply(func, pack);
}
