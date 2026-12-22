extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_1407F10A0)(void* pMemory, int nFlags);
extern Free_1407F10A0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
void sub_00000001407E5090(void* pTarget, const void* pData, unsigned int nSize);   // 0x00000001407E5090

struct Shared_1407F10A0
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct Holder_1407F10A0
{
    char pad0[0x18];
    Shared_1407F10A0* pShared;              // 0x18
};

struct Name_1407F10A0
{
    char pad0[0x10];
    int nSize;                              // 0x10
    char pad14[0x0C];
    const char* pText;                      // 0x20 (when nSize < 0)
    char szInline[0x10];                    // 0x20 (when nSize >= 0)
};

struct Arg_1407F10A0
{
    Holder_1407F10A0* pHolder;              // 0x00
    Name_1407F10A0* pName;                  // 0x08
};

typedef bool (*Callback_1407F10A0)(void* pThis, Shared_1407F10A0** ppShared, bool bFlag);

struct Object_1407F10A0
{
    void** vtable;                          // 0x00
};

// 0x00000001401407F10A0
bool sub_00000001407F10A0(Object_1407F10A0* pThis, Arg_1407F10A0* pArg)
{
    Callback_1407F10A0 pfn = reinterpret_cast<Callback_1407F10A0>(pThis->vtable[0x60 / 8]);
    Shared_1407F10A0* pShared = nullptr;
    if (pArg->pHolder)
    {
        pShared = pArg->pHolder->pShared;
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefs, 1);
        Name_1407F10A0* pName = pArg->pName;
        if (pName)
        {
            const char* pText = pName->nSize < 0 ? pName->pText : pName->szInline;
            if (pText && pText[0])
                sub_00000001407E5090(&pShared, pText, (unsigned int)pName->nSize & 0x3FFFFFFF);
        }
    }
    else
    {
        pShared = reinterpret_cast<Shared_1407F10A0*>(pArg->pName);
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefs, 1);
    }
    bool bResult = pfn(pThis, &pShared, true);
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
    return bResult;
}
