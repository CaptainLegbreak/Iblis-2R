// 0x00000001407F9560  sets a property that holds an array of 3-component vectors: every element is checked against the
// property's limits, then an optional filter; the array is assigned and the optional setter and validator run, and
// if either refuses, the old array is put back

extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0
#pragma intrinsic(memcpy)

typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct Entry_1407EDAC0
{
    unsigned char aBytes[12];
};

struct Buffer_1407EDAC0;
bool sub_00000001407EEB60(Buffer_1407EDAC0* pThis, unsigned int nCapacity);   // 0x00000001407EEB60

// An array of 12-byte entries: data, count, capacity.
struct Buffer_1407EDAC0
{
    Entry_1407EDAC0* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    Buffer_1407EDAC0() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Buffer_1407EDAC0()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
        }
    }
    __forceinline Buffer_1407EDAC0& Assign(const Buffer_1407EDAC0& tOther)
    {
        if (&tOther != this)
        {
            Entry_1407EDAC0* pDest = pData;
            const Entry_1407EDAC0* pSource = tOther.pData;
            unsigned int nCount = tOther.nSize;
            if (pSource != pDest)
            {
                nSize = 0;
                if (pSource && nCount)
                {
                    if (nCount > nCapacity)
                    {
                        if (!sub_00000001407EEB60(this, nCount))
                            return *this;
                        pDest = pData;
                    }
                    nSize = nCount;
                    memcpy(pDest, pSource, nCount * sizeof(Entry_1407EDAC0));
                }
            }
        }
        return *this;
    }
};
Buffer_1407EDAC0* sub_00000001407EDAC0(Buffer_1407EDAC0* pThis, const Buffer_1407EDAC0* pOther);   // 0x00000001407EDAC0

struct Limits_1407FB030;
struct UVec3_1407FB030;
bool sub_00000001407FB030(const UVec3_1407FB030* pPoint, const Limits_1407FB030* pLimits);   // 0x00000001407FB030

// An accessor bound to an offset into the owning object; empty when both halves are zero.
template <class Fn>
struct Accessor_1407F9560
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
typedef bool (*Filter_1407F9560)(char* pObject, const Buffer_1407EDAC0* pValue, bool bCheck);
typedef bool (*Setter_1407F9560)(char* pObject, Buffer_1407EDAC0* pOld);
typedef bool (*Validate_1407F9560)(char* pObject);
struct Property_1407F9560
{
    unsigned int nFlags;                                // 0x00: bit 0 minimum, bit 1 maximum
    char unk0x04[0x04];
    Accessor_1407F9560<Validate_1407F9560> tValidate;   // 0x08
    Accessor_1407F9560<Setter_1407F9560> tSetter;       // 0x18
    Accessor_1407F9560<Filter_1407F9560> tFilter;       // 0x28
};
struct Context_1407F9560
{
    char* pObject;                  // 0x00
    char unk0x08[0x08];
    Property_1407F9560* pProperty;  // 0x10
};

// 0x00000001407F9560
bool sub_00000001407F9560(const Buffer_1407EDAC0* pValue, Buffer_1407EDAC0* pArray, Context_1407F9560* pContext)
{
    Property_1407F9560* pProperty = pContext->pProperty;
    if (pProperty->nFlags & 3)
    {
        for (unsigned int i = 0; i < pValue->nSize; ++i)
        {
            if (!sub_00000001407FB030((const UVec3_1407FB030*)&pValue->pData[i], (const Limits_1407FB030*)pProperty))
                return false;
        }
    }
    if (pProperty->tFilter.IsSet() && !pProperty->tFilter.Call(pContext->pObject, pValue, true))
        return false;
    Buffer_1407EDAC0 tOld;
    if (!pProperty->tSetter.IsSet() && !pProperty->tValidate.IsSet())
    {
        sub_00000001407EDAC0(pArray, pValue);
        return true;
    }
    tOld.Assign(*pArray);
    sub_00000001407EDAC0(pArray, pValue);
    if ((!pProperty->tSetter.IsSet() || pProperty->tSetter.Call(pContext->pObject, &tOld)) &&
        (!pProperty->tValidate.IsSet() || pProperty->tValidate.Call(pContext->pObject)))
        return true;
    pArray->Assign(tOld);
    return false;
}
