extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Object_0000000140F9C340;
struct VTable_140F9D080
{
    void (*pfDestroy)(Object_0000000140F9C340* pThis, int nFlags);
};
// A reference-counted object: its count at +8 and a value at +0x18.
struct Object_0000000140F9C340
{
    const VTable_140F9D080* pVtbl;          // 0x00
    volatile long nRefs;                    // 0x08
    char pad0C[0xC];
    int nValue;                             // 0x18
    char pad1C[4];
};
Object_0000000140F9C340* sub_0000000140F9C340(Object_0000000140F9C340* pThis);   // 0x0000000140F9C340

inline void* Alloc_140F9D080(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

// An intrusive reference to the counted object.
struct Ref_140F9D080
{
    Object_0000000140F9C340* p;

    Ref_140F9D080& operator=(Object_0000000140F9C340* pNew)
    {
        if (pNew != p)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->nRefs);
            Object_0000000140F9C340* pOld = p;
            p = pNew;
            if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
            {
                pOld->pVtbl->pfDestroy(pOld, 0);
                if (g_0000000141DE7278)
                    g_0000000141DE7278(pOld, 0);
                else
                    sub_00000001407E3030(pOld, 0);
            }
        }
        return *this;
    }
};

struct Owner_140F9D080
{
    char pad00[0x138];
    Ref_140F9D080 tObject;                  // 0x138
    char pad140[0x154 - 0x140];
    int nValue;                             // 0x154

    bool sub_0000000140F9D080();
};

// Makes the object on first use and gives it the owner's value.
// 0x0000000140F9D080
bool Owner_140F9D080::sub_0000000140F9D080()
{
    Object_0000000140F9C340* pObject = tObject.p;
    if (!pObject)
    {
        void* pMemory = Alloc_140F9D080(0x20, 8);
        pObject = pMemory ? sub_0000000140F9C340((Object_0000000140F9C340*)pMemory) : nullptr;
    }
    if (pObject)
        pObject->nValue = nValue;
    tObject = pObject;
    return true;
}
