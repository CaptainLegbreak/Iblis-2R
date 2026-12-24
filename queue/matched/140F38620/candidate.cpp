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

__forceinline void* Allocate_140F38620(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08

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
struct Content_140F38620 : Shared_00000001405A5060
{
    int nTypeId;                            // 0x10
    char pad14[4];
    int n18;                                // 0x18
    char pad1C[0x48 - 0x1C];
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
struct Object_0000000140F6A8F0;
Object_0000000140F6A8F0* sub_0000000140F6A8F0(Object_0000000140F6A8F0* pThis);   // 0x0000000140F6A8F0

struct Ref_140F38620
{
    Content_140F38620* pShared;             // 0x00

    __forceinline Ref_140F38620(Content_140F38620* p) : pShared(p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140F38620(const Ref_140F38620& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_140F38620()
    {
        if (pShared)
            pShared->Release();
    }
    __forceinline Ref_140F38620& operator=(Content_140F38620* p)
    {
        if (p != pShared)
        {
            if (p)
                p->AddRef();
            Content_140F38620* const pOld = pShared;
            pShared = p;
            if (pOld)
                pOld->Release();
        }
        return *this;
    }
    __forceinline Ref_140F38620& operator=(const Ref_140F38620& t)
    {
        if (!Same(t))
        {
            Content_140F38620* const p = t.pShared;
            if (p)
                p->AddRef();
            Content_140F38620* const pOld = pShared;
            pShared = p;
            if (pOld)
                pOld->Release();
        }
        return *this;
    }
    bool Same(const Ref_140F38620& t) const { return pShared == t.pShared; }

};

struct View_140F38230
{
    char unk0x000[0x138];
    Ref_140F38620 pContent;                 // 0x138
    char unk0x140[4];
    int n144;                               // 0x144
};
bool sub_0000000140F383D0(View_140F38230* pView, Shared_00000001405A5060* pContent);   // 0x0000000140F383D0
// iblis: differs this caller tests what comes back

// Gives the view's content, making one of the kind it asks for when there is none; no content when it can't be filled.
// 0x0000000140F38620
Content_140F38620* sub_0000000140F38620(View_140F38230* pView)
{
    Ref_140F38620 tContent(pView->pContent);
    if (!(tContent.pShared && tContent.pShared->n18 == pView->n144))
    {
        if (pView->n144 == 0)
        {
            void* const pMemory = Allocate_140F38620(0x48, 8);
            tContent = pMemory ? (Content_140F38620*)sub_0000000140F6A8F0((Object_0000000140F6A8F0*)pMemory) : nullptr;
        }
    }
    if (tContent.pShared && !sub_0000000140F383D0(pView, tContent.pShared))
    {
        sub_00000001405AD780((SharedRef_00000001405A5060*)&pView->pContent, nullptr);
        return nullptr;
    }
    pView->pContent = tContent;
    return tContent.pShared;
}
