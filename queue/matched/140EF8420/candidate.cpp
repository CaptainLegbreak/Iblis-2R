#include <new>
#include <atomic>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedIncrement)

typedef void* (*Allocate_00000001405A5060)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Allocate_00000001405A5060 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void* Allocate_140EF8420(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}
struct __declspec(novtable) Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    long volatile nWeakRefs;                // 0x0C
    int nTypeId;                            // 0x10

    Shared_00000001405A5060(int nType, const void* pVtbl) { nRefs = 0; nWeakRefs = 0; nTypeId = nType; *(const void**)this = pVtbl; }

    void AddRef() { (*(std::atomic<int>*)&nRefs)++; }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(this, 0);
            else
                sub_0000000140771F10(this, 0);
        }
    }
};
int sub_0000000140EB9C90();   // 0x0000000140EB9C90
extern const char g_00000001416CCB08[];   // 0x00000001416CCB08

struct __declspec(novtable) Content_140EF8420 : Shared_00000001405A5060
{
    const void* p18;                        // 0x18
    const void* p20;                        // 0x20
    int n28;                                // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40

    __forceinline Content_140EF8420() : Shared_00000001405A5060(sub_0000000140EB9C90(), g_00000001416CCB08), p18(nullptr), p20(nullptr), n28(0), p30(nullptr), p38(nullptr), p40(nullptr) {}
};
void sub_0000000140F570B0(Content_140EF8420* pContent);   // 0x0000000140F570B0
// iblis: differs the same object, seen through the types this unit names

struct Ref_140EF8420
{
    Content_140EF8420* pShared;             // 0x00

    __forceinline Ref_140EF8420(Content_140EF8420* p) : pShared(p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140EF8420(const Ref_140EF8420& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_140EF8420()
    {
        if (pShared)
            pShared->Release();
    }
    __forceinline Ref_140EF8420& operator=(Content_140EF8420* p)
    {
        if (p != pShared)
        {
            if (p)
                p->AddRef();
            Content_140EF8420* const pOld = pShared;
            pShared = p;
            if (pOld)
                pOld->Release();
        }
        return *this;
    }
    __forceinline Ref_140EF8420& operator=(const Ref_140EF8420& t)
    {
        if (!Same(t))
        {
            Content_140EF8420* const p = t.pShared;
            if (p)
                p->AddRef();
            Content_140EF8420* const pOld = pShared;
            pShared = p;
            if (pOld)
                pOld->Release();
        }
        return *this;
    }
    bool Same(const Ref_140EF8420& t) const { return pShared == t.pShared; }

};

struct View_140EF8420
{
    char unk0x000[0x138];
    Ref_140EF8420 pContent;                 // 0x138
    char unk0x140[8];
    int n148;                               // 0x148
    char unk0x14C[0x160 - 0x14C];
    char a160[0x1E0 - 0x160];               // 0x160
    const void* p1E0;                       // 0x1E0
};

// Makes an empty content, or nothing when there is no memory.
static __forceinline Content_140EF8420* Create_140EF8420()
{
    void* const pMemory = Allocate_140EF8420(0x48, 8);
    return pMemory ? new (pMemory) Content_140EF8420 : nullptr;
}

// Gives the view's content, making it when there is none, and fills it from the view.
// 0x0000000140EF8420
Content_140EF8420* sub_0000000140EF8420(View_140EF8420* pView)
{
    Ref_140EF8420 tContent(pView->pContent);
    if (!tContent.pShared)
        tContent = Create_140EF8420();
    if (tContent.pShared)
    {
        tContent.pShared->p18 = pView->a160;
        tContent.pShared->p20 = pView->p1E0;
        tContent.pShared->n28 = pView->n148;
        sub_0000000140F570B0(tContent.pShared);
    }
    pView->pContent = tContent;
    return tContent.pShared;
}
