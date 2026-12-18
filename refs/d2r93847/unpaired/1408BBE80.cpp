// Player class name -> class id lookup table (8 classes, Warlock included).
// A function-local static hash map built from an initializer list of {name, class} pairs.
namespace std
{
template<class _Elem>
class initializer_list
{
public:
    constexpr initializer_list() noexcept : _First(nullptr), _Last(nullptr) {}
    constexpr initializer_list(const _Elem* _First_arg, const _Elem* _Last_arg) noexcept : _First(_First_arg), _Last(_Last_arg) {}
    constexpr const _Elem* begin() const noexcept { return _First; }
    constexpr const _Elem* end() const noexcept { return _Last; }
    constexpr unsigned long long size() const noexcept { return static_cast<unsigned long long>(_Last - _First); }
private:
    const _Elem* _First;
    const _Elem* _Last;
};
}

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
extern "C" unsigned long _tls_index;   // 0x00000001435B44C8
DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct D2StringStrc
{
    char* pData;
    unsigned long long nLength;
    long long nCapacity;
    char aInline[0x10];

    void Assign(const char* szText, unsigned long long nLength);   // 0x0000000140076190
    // iblis: differs blz::string's (pointer, length) construction; the tree declares it with untyped arguments

    __forceinline D2StringStrc(const char* szText, unsigned long long nLength)
    {
        Assign(szText, nLength);
    }

    template<unsigned long long N>
    __forceinline D2StringStrc(const char (&szText)[N]) : D2StringStrc(szText, N - 1)
    {
    }

    __forceinline ~D2StringStrc()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
        }
    }
};

struct D2ClassNameEntryStrc
{
    D2StringStrc szName;
    int nClass;
};

struct D2ClassNameMapStrc
{
    unsigned long long nBucketCount;
    void* pFirst;
    void* pLast;
    float fMaxLoadFactor;

    __forceinline D2ClassNameMapStrc(std::initializer_list<D2ClassNameEntryStrc> tEntries)
    {
        fMaxLoadFactor = 1.0f;
        nBucketCount = 8;
        pLast = nullptr;
        pFirst = nullptr;
        Insert(tEntries.begin(), tEntries.end());
    }
    ~D2ClassNameMapStrc();   // 0x000000014007C160

    void Insert(const D2ClassNameEntryStrc* pBegin, const D2ClassNameEntryStrc* pEnd);   // 0x00000001408AE260
};

// 0x00000001408BBE80
const D2ClassNameMapStrc* sub_00000001408BBE80()
{
    static const D2ClassNameMapStrc sClassNames = {
        { "Amazon", 0 },
        { "Sorceress", 1 },
        { "Necromancer", 2 },
        { "Paladin", 3 },
        { "Barbarian", 4 },
        { "Druid", 5 },
        { "Assassin", 6 },
        { "Warlock", 7 },
    };
    return &sClassNames;
}
