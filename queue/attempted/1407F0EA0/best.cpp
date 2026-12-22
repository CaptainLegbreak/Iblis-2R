// Calls a shared-object dispatch slot with a temporary string reference built from the source arguments.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void sub_00000001407E5090(void* pOut, const char* pText, unsigned int nLength);   // 0x00000001407E5090

struct Shared_1407F0EA0
{
    virtual void Destroy(int nFlags);

    long volatile nRefs;                    // 0x08
};

struct StringData_1407F0EA0
{
    void** pVtbl;                           // 0x00
    long volatile nRefs;                    // 0x08
    char pad0C[4];                          // 0x0C
    int nLengthFlags;                       // 0x10
    char pad14[0x0C];                       // 0x14
    union
    {
        char aInline[1];                    // 0x20
        char* pHeap;                        // 0x20
    } u;

    char* Text()
    {
        return (nLengthFlags >= 0) ? u.aInline : u.pHeap;
    }
    unsigned int Length()
    {
        return (unsigned int)nLengthFlags & 0x3FFFFFFF;
    }
};

struct Holder_1407F0EA0
{
    char pad00[0x18];
    Shared_1407F0EA0* pShared18;            // 0x18
};
struct Source_1407F0EA0
{
    Holder_1407F0EA0* pA;                   // 0x00
    StringData_1407F0EA0* pB;               // 0x08
};
struct Vtbl_1407F0EA0
{
    void* aSlots[8];                        // 0x00
    bool (*pfn)(void* pThis, Shared_1407F0EA0** ppTemp, void* pArg, bool bFlag);   // 0x40
};
struct Dispatch_1407F0EA0
{
    Vtbl_1407F0EA0* pVtbl;                  // 0x00
};

// 0x00000001407F0EA0
bool sub_00000001407F0EA0(Dispatch_1407F0EA0* pDispatch, Source_1407F0EA0* pSource, void* pArg)
{
    bool (*pfn)(void* pThis, Shared_1407F0EA0** ppTemp, void* pArg, bool bFlag) = pDispatch->pVtbl->pfn;
    Shared_1407F0EA0* pTemp = nullptr;
    if (pSource->pA)
    {
        pTemp = pSource->pA->pShared18;
        if (pTemp)
            _InterlockedIncrement(&pTemp->nRefs);
        StringData_1407F0EA0* pText = pSource->pB;
        if (pText)
        {
            char* pData = pText->Text();
            if (pData && *pData)
                sub_00000001407E5090(&pTemp, pText->Text(), pText->Length());
        }
    }
    else
    {
        pTemp = (Shared_1407F0EA0*)pSource->pB;
        if (pTemp)
            _InterlockedIncrement(&pTemp->nRefs);
    }

    bool pResult = pfn(pDispatch, &pTemp, pArg, true);

    Shared_1407F0EA0* pRelease = pTemp;
    if (pRelease && _InterlockedExchangeAdd(&pRelease->nRefs, -1) == 1)
    {
        pRelease->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pRelease, 0);
        else
            sub_00000001407E3030(pRelease, 0);
    }
    return pResult;
}
