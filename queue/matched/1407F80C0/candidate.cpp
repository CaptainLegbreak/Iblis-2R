// Sets an array property through its accessors: an optional filter on the new value, then the array is
// assigned and the optional setter and validator run; if either refuses, the old array is put back.
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both
struct Element_1407EE6B0;
void sub_00000001407EE6B0(Element_1407EE6B0* pData, int nNewCount, unsigned int nOldCount);   // 0x00000001407EE6B0

// An array of elements that each hold an array.
struct RefArray_1407F80C0
{
    Element_1407EE6B0* ppItems;     // 0x00: elements with an array at the front
    int nCount;                     // 0x08
    int nCapacity;                  // 0x0C
    RefArray_1407F80C0() : ppItems(nullptr), nCount(0), nCapacity(0) {}
    ~RefArray_1407F80C0()
    {
        if (ppItems)
        {
            sub_00000001407EE6B0(ppItems, 0, nCount);
            if (ppItems)
            {
                if (g_0000000141DE7278)
                    g_0000000141DE7278(ppItems, 0);
                else
                    sub_00000001407E3030(ppItems, 0);
            }
        }
    }
};
void sub_00000001407ED740(RefArray_1407F80C0* pDst, const RefArray_1407F80C0* pSrc);   // 0x00000001407ED740

// An accessor bound to an offset into the owning object; empty when both halves are zero.
template <class Fn>
struct Accessor_1407F80C0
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
typedef bool (*Filter_1407F80C0)(char* pObject, const RefArray_1407F80C0* pValue, bool bCheck);
typedef bool (*Setter_1407F80C0)(char* pObject, RefArray_1407F80C0* pOld);
typedef bool (*Validate_1407F80C0)(char* pObject);
struct Property_1407F80C0
{
    char unk0x00[0x08];
    Accessor_1407F80C0<Validate_1407F80C0> tValidate;   // 0x08
    Accessor_1407F80C0<Setter_1407F80C0> tSetter;       // 0x18
    Accessor_1407F80C0<Filter_1407F80C0> tFilter;       // 0x28
};
struct Context_1407F80C0
{
    char* pObject;                  // 0x00
    char unk0x08[0x08];
    Property_1407F80C0* pProperty;  // 0x10
};
// 0x00000001407F80C0
bool sub_00000001407F80C0(const RefArray_1407F80C0* pValue, RefArray_1407F80C0* pArray, Context_1407F80C0* pContext)
{
    Property_1407F80C0* pProperty = pContext->pProperty;
    if (pProperty->tFilter.IsSet() && !pProperty->tFilter.Call(pContext->pObject, pValue, true))
        return false;
    RefArray_1407F80C0 tOld;
    if (!pProperty->tSetter.IsSet() && !pProperty->tValidate.IsSet())
    {
        sub_00000001407ED740(pArray, pValue);
        return true;
    }
    sub_00000001407ED740(&tOld, pArray);
    sub_00000001407ED740(pArray, pValue);
    if ((!pProperty->tSetter.IsSet() || pProperty->tSetter.Call(pContext->pObject, &tOld)) &&
        (!pProperty->tValidate.IsSet() || pProperty->tValidate.Call(pContext->pObject)))
        return true;
    sub_00000001407ED740(pArray, &tOld);
    return false;
}
