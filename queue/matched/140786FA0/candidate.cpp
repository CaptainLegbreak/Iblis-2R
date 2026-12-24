// Sets an array property through its accessors: an optional filter on the new value, then the array is
// assigned and the optional setter and validator run; if either refuses, the old array is put back.
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both
struct Element_14077D590;
void sub_000000014077D590(Element_14077D590* pData, int nNewCount, unsigned int nOldCount);   // 0x000000014077D590

// An array of elements that each hold an array.
struct RefArray_140786FA0
{
    Element_14077D590* ppItems;     // 0x00: elements with an array at the front
    int nCount;                     // 0x08
    int nCapacity;                  // 0x0C
    RefArray_140786FA0() : ppItems(nullptr), nCount(0), nCapacity(0) {}
    ~RefArray_140786FA0()
    {
        if (ppItems)
        {
            sub_000000014077D590(ppItems, 0, nCount);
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
void sub_000000014077C620(RefArray_140786FA0* pDst, const RefArray_140786FA0* pSrc);   // 0x000000014077C620

// An accessor bound to an offset into the owning object; empty when both halves are zero.
template <class Fn>
struct Accessor_140786FA0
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
typedef bool (*Filter_140786FA0)(char* pObject, const RefArray_140786FA0* pValue, bool bCheck);
typedef bool (*Setter_140786FA0)(char* pObject, RefArray_140786FA0* pOld);
typedef bool (*Validate_140786FA0)(char* pObject);
struct Property_140786FA0
{
    char unk0x00[0x08];
    Accessor_140786FA0<Validate_140786FA0> tValidate;   // 0x08
    Accessor_140786FA0<Setter_140786FA0> tSetter;       // 0x18
    Accessor_140786FA0<Filter_140786FA0> tFilter;       // 0x28
};
struct Context_140786FA0
{
    char* pObject;                  // 0x00
    char unk0x08[0x08];
    Property_140786FA0* pProperty;  // 0x10
};
// 0x0000000140786FA0
bool sub_0000000140786FA0(const RefArray_140786FA0* pValue, RefArray_140786FA0* pArray, Context_140786FA0* pContext)
{
    Property_140786FA0* pProperty = pContext->pProperty;
    if (pProperty->tFilter.IsSet() && !pProperty->tFilter.Call(pContext->pObject, pValue, true))
        return false;
    RefArray_140786FA0 tOld;
    if (!pProperty->tSetter.IsSet() && !pProperty->tValidate.IsSet())
    {
        sub_000000014077C620(pArray, pValue);
        return true;
    }
    sub_000000014077C620(&tOld, pArray);
    sub_000000014077C620(pArray, pValue);
    if ((!pProperty->tSetter.IsSet() || pProperty->tSetter.Call(pContext->pObject, &tOld)) &&
        (!pProperty->tValidate.IsSet() || pProperty->tValidate.Call(pContext->pObject)))
        return true;
    sub_000000014077C620(pArray, &tOld);
    return false;
}
