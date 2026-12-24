// Sets an array property through its accessors: an optional filter on the new value, then the array is
// assigned and the optional setter and validator run; if either refuses, the old array is put back.
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both
struct Counted_140775010;
void sub_0000000140775010(Counted_140775010** ppItems, int nFirst, int nEnd);   // 0x0000000140775010

// An array of counted references.
struct RefArray_140786E60
{
    Counted_140775010** ppItems;    // 0x00
    int nCount;                     // 0x08
    int nCapacity;                  // 0x0C
    RefArray_140786E60() : ppItems(nullptr), nCount(0), nCapacity(0) {}
    ~RefArray_140786E60()
    {
        if (ppItems)
        {
            sub_0000000140775010(ppItems, 0, nCount);
            if (ppItems)
            {
                if (g_0000000141CF8068)
                    g_0000000141CF8068(ppItems, 0);
                else
                    sub_0000000140771F10(ppItems, 0);
            }
        }
    }
};
void sub_000000014077C460(RefArray_140786E60* pDst, const RefArray_140786E60* pSrc);   // 0x000000014077C460

// An accessor bound to an offset into the owning object; empty when both halves are zero.
template <class Fn>
struct Accessor_140786E60
{
    long long nOffset;              // 0x00
    Fn pfn;                         // 0x08
    bool IsSet() const { return nOffset || pfn; }
    template <class... Args> bool Call(char* pObject, Args... args) const
    {
        char* pThis = pObject + nOffset;
        Fn pfnCall = *const_cast<const volatile Fn*>(&pfn);   // non-original: volatile keeps the code pointer in a register
        return pfnCall(pThis, args...);
    }
};
typedef bool (*Filter_140786E60)(char* pObject, const RefArray_140786E60* pValue, bool bCheck);
typedef bool (*Setter_140786E60)(char* pObject, RefArray_140786E60* pOld);
typedef bool (*Validate_140786E60)(char* pObject);
struct Property_140786E60
{
    char unk0x00[0x08];
    Accessor_140786E60<Validate_140786E60> tValidate;   // 0x08
    Accessor_140786E60<Setter_140786E60> tSetter;       // 0x18
    Accessor_140786E60<Filter_140786E60> tFilter;       // 0x28
};
struct Context_140786E60
{
    char* pObject;                  // 0x00
    char unk0x08[0x08];
    Property_140786E60* pProperty;  // 0x10
};
// 0x0000000140786E60
bool sub_0000000140786E60(const RefArray_140786E60* pValue, RefArray_140786E60* pArray, Context_140786E60* pContext)
{
    Property_140786E60* pProperty = pContext->pProperty;
    if (pProperty->tFilter.IsSet() && !pProperty->tFilter.Call(pContext->pObject, pValue, true))
        return false;
    RefArray_140786E60 tOld;
    if (!pProperty->tSetter.IsSet() && !pProperty->tValidate.IsSet())
    {
        sub_000000014077C460(pArray, pValue);
        return true;
    }
    sub_000000014077C460(&tOld, pArray);
    sub_000000014077C460(pArray, pValue);
    if ((!pProperty->tSetter.IsSet() || pProperty->tSetter.Call(pContext->pObject, &tOld)) &&
        (!pProperty->tValidate.IsSet() || pProperty->tValidate.Call(pContext->pObject)))
        return true;
    sub_000000014077C460(pArray, &tOld);
    return false;
}
