// iblis: std:c++17
// EnTT: basic_view<Component>::each with the visitor that copies a component from one registry to another: each entity
// is looked up in the source-to-target list, starting from the last hit, and its component is added to the target.
#include <new>
#include <tuple>
#include <utility>

struct Component_1406FB430
{
    float fX;                       // 0x00
    float fY;                       // 0x04
    int nZ;                         // 0x08

    Component_1406FB430() {}
};

struct Vector_1406FBE60;
void* sub_00000001406FBE60(Vector_1406FBE60* pVector, void* pWhere, void* pValue);   // 0x00000001406FBE60
struct SparseSet_1405394F0;
void sub_00000001405394F0(SparseSet_1405394F0* pSet, unsigned int nEntity);   // 0x00000001405394F0
struct Registry_1405922D0;
struct Pool_1405922D0;
Pool_1405922D0& sub_000000014058F7B0(Registry_1405922D0* pRegistry);   // 0x000000014058F7B0

template <typename T>
struct Vector_1406FB430
{
    T* pBegin;                      // 0x00
    T* pEnd;                        // 0x08
    T* pCapacity;                   // 0x10

    unsigned long long size() const { return (unsigned long long)(pEnd - pBegin); }
    bool full() const { return pEnd == pCapacity; }
    void advance() { ++pEnd; }
    void append(const T& value) { *pEnd = value; ++pEnd; }
    void grow(T& value) { sub_00000001406FBE60(reinterpret_cast<Vector_1406FBE60*>(this), pEnd, &value); }
    const T& operator[](unsigned long long nPos) const { return pBegin[nPos]; }
    T& operator[](unsigned long long nPos) { return pBegin[nPos]; }
    void push_back(const T& value)
    {
        if (pEnd != pCapacity)
        {
            *pEnd = value;
            ++pEnd;
        }
        else
            sub_00000001406FBE60(reinterpret_cast<Vector_1406FBE60*>(this), pEnd, const_cast<T*>(&value));
    }
};

template <typename T>
struct Iterator_1406FB430
{
    const Vector_1406FB430<T>* packed;
    long long index;

    Iterator_1406FB430(const Vector_1406FB430<T>& ref, const long long idx) noexcept : packed{ &ref }, index{ idx } {}
    Iterator_1406FB430() noexcept = default;

    Iterator_1406FB430& operator++() noexcept { return --index, *this; }
    bool operator==(const Iterator_1406FB430& other) const noexcept { return other.index == index; }
    const T* operator->() const
    {
        const auto pos = (unsigned long long)(index - 1u);
        return &(*packed)[pos];
    }
    const T& operator*() const { return *operator->(); }
};

struct Registry_1406FB430;
struct Delegate_1406FB430
{
    void (*fn)(void* pData, Registry_1406FB430& owner, unsigned int nEntity);   // 0x00
    void* pData;                                                                // 0x08

    void operator()(Registry_1406FB430& owner, unsigned int nEntity) const { return fn(pData, owner, nEntity); }
};

struct SparseSet_1406FB430
{
    void* pVtbl;                                    // 0x00
    void* aSparse[3];                               // 0x08
    Vector_1406FB430<unsigned int> packed;          // 0x20

    unsigned long long size() const { return packed.size(); }
    Iterator_1406FB430<unsigned int> begin() const { return { packed, (long long)packed.size() }; }
    Iterator_1406FB430<unsigned int> end() const { return { packed, 0 }; }
};
struct Pool_1406FB430 : SparseSet_1406FB430
{
    Vector_1406FB430<Component_1406FB430> instances;   // 0x38
    Vector_1406FB430<Delegate_1406FB430> construction; // 0x50

    Iterator_1406FB430<Component_1406FB430> begin() const
    {
        const long long pos = SparseSet_1406FB430::size();
        return { instances, pos };
    }
    Iterator_1406FB430<Component_1406FB430> end() const { return { instances, 0 }; }

    void emplace(Registry_1406FB430& owner, const unsigned int entity, Component_1406FB430 value)
    {
        if (instances.pEnd != instances.pCapacity)
        {
            *instances.pEnd = value;
            Vector_1406FB430<Component_1406FB430>* p = &instances;
            ++p->pEnd;
        }
        else
            sub_00000001406FBE60(reinterpret_cast<Vector_1406FBE60*>(&instances), instances.pEnd, &value);
        sub_00000001405394F0(reinterpret_cast<SparseSet_1405394F0*>(this), entity);
        for (const Delegate_1406FB430 *it = construction.pBegin, *pLast = construction.pEnd; it != pLast; ++it)
            (*it)(owner, entity);
    }
};

struct Registry_1406FB430
{
    void emplace(const unsigned int entity, const Component_1406FB430& value)
    {
        reinterpret_cast<Pool_1406FB430&>(sub_000000014058F7B0(reinterpret_cast<Registry_1405922D0*>(this))).emplace(*this, entity, value);
    }
};

struct Entry_1406FB430
{
    unsigned int nSource;           // 0x00
    unsigned int nTarget;           // 0x04
};
struct Copier_1406FB430
{
    void* pSource;                      // 0x00
    Registry_1406FB430* pTarget;        // 0x08
    Entry_1406FB430* pEntries;          // 0x10
    unsigned long long nEntries;        // 0x18

    Entry_1406FB430* begin() { return pEntries; }
    Entry_1406FB430* end() { return pEntries + nEntries; }
    static Entry_1406FB430* Scan(Entry_1406FB430* it, Entry_1406FB430* pLast, unsigned int nEntity)
    {
        for (; it != pLast; ++it)
            if (it->nSource == nEntity)
                break;
        return it;
    }
    Entry_1406FB430* Find(unsigned int nEntity, Entry_1406FB430* pHint)
    {
        Entry_1406FB430* it = Scan(pHint, end(), nEntity);
        if (it != end())
            return it;
        it = Scan(begin(), pHint, nEntity);
        return it != pHint ? it : end();
    }
};
struct Visitor_1406FB430
{
    Copier_1406FB430* pCopier;          // 0x00
    Entry_1406FB430*& pHint;            // 0x08

    void operator()(const unsigned int entity, const Component_1406FB430& value) const
    {
        Entry_1406FB430* it = pCopier->Find(entity, pHint);
        if (it != pCopier->end())
        {
            pCopier->pTarget->emplace(it->nTarget, value);
            pHint = it;
        }
    }
};

struct IterableIterator_1406FB430
{
    using Entities = Iterator_1406FB430<unsigned int>;
    using Values = Iterator_1406FB430<Component_1406FB430>;

    IterableIterator_1406FB430() noexcept : IterableIterator_1406FB430{ Entities{}, Values{} } {}
    IterableIterator_1406FB430(Entities a, Values b) noexcept : it{ a, b } {}

    IterableIterator_1406FB430& operator++() noexcept { return (++std::get<Entities>(it), ++std::get<Values>(it)), *this; }
    std::tuple<unsigned int, const Component_1406FB430&> operator*() const noexcept
    {
        return { *std::get<Entities>(it), *std::get<Values>(it) };
    }
    bool operator==(const IterableIterator_1406FB430& other) const noexcept { return std::get<0>(other.it) == std::get<0>(it); }
    bool operator!=(const IterableIterator_1406FB430& other) const noexcept { return !(*this == other); }

private:
    std::tuple<Entities, Values> it;
};
struct Iterable_1406FB430
{
    Pool_1406FB430* const pool;

    IterableIterator_1406FB430 begin() const noexcept
    {
        return pool ? IterableIterator_1406FB430{ pool->SparseSet_1406FB430::begin(), pool->begin() } : IterableIterator_1406FB430{};
    }
    IterableIterator_1406FB430 end() const noexcept
    {
        return pool ? IterableIterator_1406FB430{ pool->SparseSet_1406FB430::end(), pool->end() } : IterableIterator_1406FB430{};
    }
};

struct View_1406FB430
{
    Pool_1406FB430* const pool;         // 0x00

    Iterable_1406FB430 each() const noexcept { return Iterable_1406FB430{ pool }; }
    void Each(Visitor_1406FB430 func) const;
};

// 0x00000001406FB430
void View_1406FB430::Each(Visitor_1406FB430 func) const
{
    for (const auto pack : each())
        std::apply(func, pack);
}
