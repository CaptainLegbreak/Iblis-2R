// iblis: fp:fast
#include <intrin.h>

struct Mode_140ECE2E0
{
    float fScale;                                    // +0x00
    char _unk0x04[0x28 - 0x04];
};

extern int g_0000000141D1E8AC;                       // 0x0000000141D1E8AC
extern const Mode_140ECE2E0 g_00000001415E7A80[];    // 0x00000001415E7A80
extern int g_0000000141C48F60;                       // 0x0000000141C48F60

struct Guard_1408CD130;
struct SharedLock_1408CD130;
Guard_1408CD130* sub_00000001408CD130(Guard_1408CD130* pThis,SharedLock_1408CD130* pLock);   // 0x00000001408CD130
void sub_0000000140776D20(void* dest, const void* source, long long length);   // 0x0000000140776D20

// Holds a spin lock while it lives.
struct SpinGuard_140ECE370
{
    long volatile* pLock;

    __forceinline explicit SpinGuard_140ECE370(long volatile* p) { sub_00000001408CD130(reinterpret_cast<Guard_1408CD130*>(this), (SharedLock_1408CD130*)((void*)p)); }
    __forceinline ~SpinGuard_140ECE370()
    {
        long volatile* p = pLock;
        _mm_mfence();
        _InterlockedExchange(p, 0);
    }
};

// A bound call: an object and the function to call with it.
struct Delegate_140E8AF90
{
    void* pObject;                                   // +0x00
    void (*pfnCall)(void*);                          // +0x08
};
struct Index_140E8AF90 { int nIndex; };
struct Array_140E8AF90
{
    Delegate_140E8AF90* pData;                       // +0x00
    unsigned int nSize;                              // +0x08
    unsigned int nCapacity;                          // +0x0C

    __forceinline unsigned int FindLast(void* pObject, void (*pfnCall)(void*)) const
    {
        unsigned int i = nSize;
        while (i)
        {
            --i;
            if (pData[i].pObject == pObject && pData[i].pfnCall == pfnCall)
                return i;
        }
        return g_0000000141C48F60;
    }
    __forceinline void Erase(unsigned int nIndex)
    {
        unsigned int nNext = nIndex + 1;
        unsigned int nTail = nSize - nNext;
        if (nTail != 0)
            sub_0000000140776D20(pData + nIndex, pData + nNext, (unsigned long long)nTail * sizeof(Delegate_140E8AF90));
        nSize = nTail + nIndex;
    }
};
Index_140E8AF90* sub_0000000140E8AF90(Array_140E8AF90* pArray, Index_140E8AF90* pIndex, const Delegate_140E8AF90* pDelegate);   // 0x0000000140E8AF90

struct Event_140ECE370
{
    Array_140E8AF90 tHandlers;                       // +0x00
    long volatile nLock;                             // +0x10
    int volatile nVersion;                           // +0x14

    __forceinline void Add(const Delegate_140E8AF90& t)
    {
        SpinGuard_140ECE370 tGuard(&nLock);
        Index_140E8AF90 tIndex;
        sub_0000000140E8AF90(&tHandlers, &tIndex, &t);
    }
    __forceinline void Remove(void* pObject, void (*pfnCall)(void*))
    {
        SpinGuard_140ECE370 tGuard(&nLock);
        unsigned int nIndex = tHandlers.FindLast(pObject, pfnCall);
        if (nIndex != g_0000000141C48F60)
        {
            tHandlers.Erase(nIndex);
            ++nVersion;
        }
    }
};
// The list called when the display mode changes.
extern Event_140ECE370 g_0000000141DCBD80;           // 0x0000000141DCBD80
// iblis: differs the other units only pass its address; here its list, lock and change count are used in place

struct CallbackList_140782400
{
    void* p00;
    void sub_0000000140782400();   // 0x0000000140782400
};

struct Object_140ECE2E0
{
    char _unk0x000[0x1CC];
    bool bEnabled;                                   // +0x1CC
    char _unk0x1CD[0x1D0 - 0x1CD];
    float fScaledX;                                  // +0x1D0
    float fScaledY;                                  // +0x1D4
    float fX;                                        // +0x1D8
    float fY;                                        // +0x1DC
    char _unk0x1E0[0x1F0 - 0x1E0];
    CallbackList_140782400 tChild;                   // +0x1F0
};

void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
void sub_0000000140ECE2E0(Object_140ECE2E0* pObject);   // 0x0000000140ECE2E0

// Sets the position for the current mode and whether it follows the mode's changes, and updates the child.
// 0x0000000140ECE370
void sub_0000000140ECE370(Object_140ECE2E0* pObject, bool bEnabled, float fX, float fY)
{
    if (pObject->bEnabled != bEnabled)
    {
        if (!bEnabled)
            g_0000000141DCBD80.Remove(sub_00000001402DCFB0(pObject), (void (*)(void*))sub_0000000140ECE2E0);
        else
        {
            Delegate_140E8AF90 tCall;
            tCall.pfnCall = (void (*)(void*))sub_0000000140ECE2E0;
            tCall.pObject = sub_00000001402DCFB0(pObject);
            g_0000000141DCBD80.Add(tCall);
        }
    }
    if (pObject->bEnabled == bEnabled && fX == pObject->fScaledX && fY == pObject->fScaledY)
        return;

    const Mode_140ECE2E0& tMode = g_00000001415E7A80[g_0000000141D1E8AC];
    pObject->fScaledX = fX;
    pObject->fScaledY = fY;
    pObject->bEnabled = bEnabled;
    pObject->fX = fX * tMode.fScale;
    pObject->fY = fY * tMode.fScale;
    if (fX < 0.0f)
    {
        pObject->fScaledX = -1.0f;
        pObject->fX = -1.0f;
    }
    if (fY < 0.0f)
    {
        pObject->fScaledY = -1.0f;
        pObject->fY = -1.0f;
    }
    pObject->tChild.sub_0000000140782400();
}
