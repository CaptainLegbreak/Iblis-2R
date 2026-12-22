// 0x0000000140FB5D70  returns the owner's shared object, creating and initialising it on first use
#include <intrin.h>
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern long volatile g_0000000141EBB248; // 0x0000000141EBB248
extern const char g_00000001417B9EA8[]; // 0x00000001417B9EA8
struct Object_140FD9A10{const void* pVtbl;int volatile n08,n0C;int nTypeId;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;int n50;
    void sub_0000000140FD9C50(void* pSource, void* pData, unsigned char nFlag);   // 0x0000000140FD9C50
};
Object_140FD9A10* sub_0000000140FD9A10(void* pMemory);   // 0x0000000140FD9A10
// iblis: differs the constructor, called as a function on the new memory (it returns the object, which is tested)

struct Base_140FB5D70
{
    virtual void Destroy(int nFlags);
};

struct Ref_140FB5D70
{
    Object_140FD9A10* p;

    explicit Ref_140FB5D70(Object_140FD9A10* pObject) : p(pObject)
    {
        if (p)
            _InterlockedIncrement((long volatile*)&p->n08);
    }
    ~Ref_140FB5D70() { Release(p); }
    static void Release(Object_140FD9A10* pObject)
    {
        if (pObject && _InterlockedExchangeAdd((long volatile*)&pObject->n08, -1) == 1)
        {
            ((Base_140FB5D70*)pObject)->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pObject, 0);
            else
                sub_00000001407E3030(pObject, 0);
        }
    }
};

struct Owner_140FB5D70
{
    char pad000[0x138];
    Object_140FD9A10* pShared;              // 0x138
    char pad140[0x160 - 0x140];
    unsigned char nFlag;                    // 0x160
    char pad161[7];
    void* pData;                            // 0x168
    char pad170[8];
    char aSource[8];                        // 0x178

    Object_140FD9A10* GetShared();
};

inline Object_140FD9A10* Create_140FB5D70()
{
    void* pMemory;
    if (g_0000000141DE7268)
        pMemory = g_0000000141DE7268(0x58, 8, 0);
    else
        pMemory = sub_00000001407E2F70(0x58, 8, 0);
    if (!pMemory)
        return nullptr;
    return sub_0000000140FD9A10(pMemory);
}

__forceinline void* Allocate_140FB5D70(AllocHook_1407E3940 pfnHook, unsigned long long nSize)
{
    void* pMemory;
    if (pfnHook)
        pMemory = pfnHook(nSize, 8, 0);
    else
        pMemory = sub_00000001407E2F70(nSize, 8, 0);
    return pMemory;
}

// 0x0000000140FB5D70
Object_140FD9A10* Owner_140FB5D70::GetShared()
{
    Object_140FD9A10* p = pShared;
    if (!p)
    {
        void* pMemory = Allocate_140FB5D70(g_0000000141DE7268, 0x58);
        if (!pMemory)
            goto Assign;
        Object_140FD9A10* pNew = sub_0000000140FD9A10(pMemory);
        if (!pNew)
            goto Assign;
        p = pNew;
    }
    _InterlockedIncrement((long volatile*)&p->n08);
    p->sub_0000000140FD9C50(aSource, pData, nFlag);
Assign:
    Object_140FD9A10* pOld = pShared;
    if (pOld != p)
    {
        if (p)
            _InterlockedIncrement((long volatile*)&p->n08);
        pOld = pShared;
        pShared = p;
        Ref_140FB5D70::Release(pOld);
    }
    Ref_140FB5D70::Release(p);
    return p;
}
