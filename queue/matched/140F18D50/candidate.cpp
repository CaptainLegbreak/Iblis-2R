extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Object_0000000140F18010;
struct VTable_140F18D50
{
    void (*pfDestroy)(Object_0000000140F18010* pThis, int nFlags);
};
// A reference-counted object: its count at +8 and a value at +0x18.
struct Object_0000000140F18010
{
    const VTable_140F18D50* pVtbl;          // 0x00
    volatile long nRefs;                    // 0x08
    char pad0C[0xC];
    int nValue;                             // 0x18
    char pad1C[4];
};
Object_0000000140F18010* sub_0000000140F18010(Object_0000000140F18010* pThis);   // 0x0000000140F18010

inline void* Alloc_140F18D50(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

// An intrusive reference to the counted object.
struct Ref_140F18D50
{
    Object_0000000140F18010* p;

    Ref_140F18D50& operator=(Object_0000000140F18010* pNew)
    {
        if (pNew != p)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->nRefs);
            Object_0000000140F18010* pOld = p;
            p = pNew;
            if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
            {
                pOld->pVtbl->pfDestroy(pOld, 0);
                if (g_0000000141CF8068)
                    g_0000000141CF8068(pOld, 0);
                else
                    sub_0000000140771F10(pOld, 0);
            }
        }
        return *this;
    }
};

struct Owner_140F18D50
{
    char pad00[0x138];
    Ref_140F18D50 tObject;                  // 0x138
    char pad140[0x154 - 0x140];
    int nValue;                             // 0x154

    bool sub_0000000140F18D50();
};

// Makes the object on first use and gives it the owner's value.
// 0x0000000140F18D50
bool Owner_140F18D50::sub_0000000140F18D50()
{
    Object_0000000140F18010* pObject = tObject.p;
    if (!pObject)
    {
        void* pMemory = Alloc_140F18D50(0x20, 8);
        pObject = pMemory ? sub_0000000140F18010((Object_0000000140F18010*)pMemory) : nullptr;
    }
    if (pObject)
        pObject->nValue = nValue;
    tObject = pObject;
    return true;
}
