// D2R-only (8 classes, Warlock included): the dynamic initializer of the class-name -> character-select cursor map
// (cursor ids, string ids, class id, select/deselect cursor names, a variant), sorted by name.
// NON-ORIGINAL FORM: the original is the compiler's dynamic initializer (??__E) of a global; match.py has no marker
// for a ??__E / ??__F symbol, so the initializer is written as a function that placement-constructs the marked global
// and registers its destructor thunk (0x141CABAD0) with atexit, as the compiler's initializer does. Rework this into
// `Map gClassCursors = { ... };` once the tools can mark a dynamic initializer.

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
private:
    const _Elem* _First;
    const _Elem* _Last;
};
}

using Size = unsigned long long;

inline void* operator new(Size, void* pWhere) noexcept
{
    return pWhere;
}

extern "C" int atexit(void (*pfCallback)());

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
DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct D2StringViewStrc
{
    const char* szText;
    Size nLength;

    template<Size N>
    __forceinline D2StringViewStrc(const char (&szLiteral)[N]) : szText(szLiteral), nLength(N - 1)
    {
    }
};

struct D2ClassCursorInfoStrc
{
    int nCursorId;
    int nStringId;
    unsigned char nClass;
    const char* szSelectCursor;
    const char* szDeselectCursor;
    unsigned char nVariant;
};

struct D2ClassCursorEntryStrc
{
    D2StringViewStrc tName;
    D2ClassCursorInfoStrc tInfo;

    __forceinline D2ClassCursorEntryStrc(const D2StringViewStrc& tKey, const D2ClassCursorInfoStrc& tValue) : tName(tKey), tInfo(tValue)
    {
    }
};

struct D2ClassCursorNodeStrc
{
    void* pParent;
    D2ClassCursorNodeStrc* pRight;                   // +0x08
    D2ClassCursorNodeStrc* pLeft;                    // +0x10
};

struct D2StringLess
{
};

struct D2DefaultAllocator
{
};

struct D2ClassCursorMapStrc
{
    D2ClassCursorNodeStrc* pRoot;
    void* pLeftmost;
    void* pRightmost;
    bool bFlag;
    Size nCount;

    D2ClassCursorMapStrc(std::initializer_list<D2ClassCursorEntryStrc> tEntries, const D2StringLess& tLess = D2StringLess(), const D2DefaultAllocator& tAllocator = D2DefaultAllocator());   // 0x000000014154B970

    __forceinline ~D2ClassCursorMapStrc()
    {
        Erase(pRoot);
    }

    // 0x0000000140132030
    void Erase(D2ClassCursorNodeStrc* pNode)
    {
        while (pNode)
        {
            Erase(pNode->pRight);
            D2ClassCursorNodeStrc* pNext = pNode->pLeft;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pNode);
            pNode = pNext;
        }
    }
};

extern D2ClassCursorMapStrc gClassCursors;   // 0x0000000143BBED18

// 0x0000000141CABAD0
static void sub_0000000141CABAD0_DestroyClassCursors()
{
    gClassCursors.~D2ClassCursorMapStrc();
}

// 0x000000014006FD90
void sub_000000014006FD90_InitClassCursors()
{
    new (&gClassCursors) D2ClassCursorMapStrc({
        { "Amazon", { 0xFAB, 0x1408, 0, "cursor_amazon_select", "cursor_amazon_deselect", 1 } },
        { "Assassin", { 0xFAD, 0x57F7, 6, "cursor_assassin_select", "cursor_assassin_deselect", 2 } },
        { "Barbarian", { 0xFA7, 0x140A, 4, "cursor_barbarian_select", "cursor_barbarian_deselect", 1 } },
        { "Druid", { 0xFAC, 0x57F6, 5, "cursor_druid_select", "cursor_druid_deselect", 2 } },
        { "Necromancer", { 0xFA9, 0x1409, 2, "cursor_necromancer_select", "cursor_necromancer_deselect", 1 } },
        { "Paladin", { 0xFA8, 0x140C, 3, "cursor_paladin_select", "cursor_paladin_deselect", 1 } },
        { "Sorceress", { 0xFAA, 0x140B, 1, "cursor_sorceress_select", "cursor_sorceress_deselect", 1 } },
        { "Warlock", { 0x6BAF, 0x6BB0, 7, "cursor_warlock_select_hd", "cursor_warlock_deselect_hd", 3 } },
    });
    atexit(sub_0000000141CABAD0_DestroyClassCursors);
}
