// 0x0000000140F31A40  returns the owner's shared object, creating and initialising it on first use
#include <intrin.h>
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern long volatile g_0000000141DCBE74; // 0x0000000141DCBE74
extern const char g_00000001416CC8D0[]; // 0x00000001416CC8D0
struct Object_140F55740{const void* pVtbl;int volatile n08,n0C;int nTypeId;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;int n50;
    void sub_0000000140F55980(void* pSource, void* pData, unsigned char nFlag);   // 0x0000000140F55980
};
Object_140F55740* sub_0000000140F55740(void* pMemory);   // 0x0000000140F55740
// iblis: differs the constructor, called as a function on the new memory (it returns the object, which is tested)

struct Base_140F31A40
{
    virtual void Destroy(int nFlags);
};

struct Ref_140F31A40
{
    Object_140F55740* p;

    explicit Ref_140F31A40(Object_140F55740* pObject) : p(pObject)
    {
        if (p)
            _InterlockedIncrement((long volatile*)&p->n08);
    }
    ~Ref_140F31A40() { Release(p); }
    static void Release(Object_140F55740* pObject)
    {
        if (pObject && _InterlockedExchangeAdd((long volatile*)&pObject->n08, -1) == 1)
        {
            ((Base_140F31A40*)pObject)->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pObject, 0);
            else
                sub_0000000140771F10(pObject, 0);
        }
    }
};

struct Owner_140F31A40
{
    char pad000[0x138];
    Object_140F55740* pShared;              // 0x138
    char pad140[0x160 - 0x140];
    unsigned char nFlag;                    // 0x160
    char pad161[7];
    void* pData;                            // 0x168
    char pad170[8];
    char aSource[8];                        // 0x178

    Object_140F55740* GetShared();
};

inline Object_140F55740* Create_140F31A40()
{
    void* pMemory;
    if (g_0000000141CF8060)
        pMemory = g_0000000141CF8060(0x58, 8, 0);
    else
        pMemory = sub_0000000140771E50(0x58, 8, 0);
    if (!pMemory)
        return nullptr;
    return sub_0000000140F55740(pMemory);
}

__forceinline void* Allocate_140F31A40(AllocHook_140772820 pfnHook, unsigned long long nSize)
{
    void* pMemory;
    if (pfnHook)
        pMemory = pfnHook(nSize, 8, 0);
    else
        pMemory = sub_0000000140771E50(nSize, 8, 0);
    return pMemory;
}

// 0x0000000140F31A40
Object_140F55740* Owner_140F31A40::GetShared()
{
    Object_140F55740* p = pShared;
    if (!p)
    {
        void* pMemory = Allocate_140F31A40(g_0000000141CF8060, 0x58);
        if (!pMemory)
            goto Assign;
        Object_140F55740* pNew = sub_0000000140F55740(pMemory);
        if (!pNew)
            goto Assign;
        p = pNew;
    }
    _InterlockedIncrement((long volatile*)&p->n08);
    p->sub_0000000140F55980(aSource, pData, nFlag);
Assign:
    Object_140F55740* pOld = pShared;
    if (pOld != p)
    {
        if (p)
            _InterlockedIncrement((long volatile*)&p->n08);
        pOld = pShared;
        pShared = p;
        Ref_140F31A40::Release(pOld);
    }
    Ref_140F31A40::Release(p);
    return p;
}
