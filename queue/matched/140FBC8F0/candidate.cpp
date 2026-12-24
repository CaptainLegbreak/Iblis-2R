#include <new>
#include <atomic>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedIncrement)

typedef void* (*Allocate_0000000140614050)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Allocate_0000000140614050 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void* Allocate_140FBC8F0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08

    void AddRef() { (*(std::atomic<int>*)&nRefs)++; }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(this, 0);
            else
                sub_00000001407E3030(this, 0);
        }
    }
};
struct Content_140FBC8F0 : Shared_0000000140614050
{
    int nTypeId;                            // 0x10
    char pad14[4];
    int n18;                                // 0x18
    char pad1C[0x48 - 0x1C];
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
struct Object_0000000140FEEBC0;
Object_0000000140FEEBC0* sub_0000000140FEEBC0(Object_0000000140FEEBC0* pThis);   // 0x0000000140FEEBC0

struct Ref_140FBC8F0
{
    Content_140FBC8F0* pShared;             // 0x00

    __forceinline Ref_140FBC8F0(Content_140FBC8F0* p) : pShared(p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140FBC8F0(const Ref_140FBC8F0& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_140FBC8F0()
    {
        if (pShared)
            pShared->Release();
    }
    __forceinline Ref_140FBC8F0& operator=(Content_140FBC8F0* p)
    {
        if (p != pShared)
        {
            if (p)
                p->AddRef();
            Content_140FBC8F0* const pOld = pShared;
            pShared = p;
            if (pOld)
                pOld->Release();
        }
        return *this;
    }
    __forceinline Ref_140FBC8F0& operator=(const Ref_140FBC8F0& t)
    {
        if (!Same(t))
        {
            Content_140FBC8F0* const p = t.pShared;
            if (p)
                p->AddRef();
            Content_140FBC8F0* const pOld = pShared;
            pShared = p;
            if (pOld)
                pOld->Release();
        }
        return *this;
    }
    bool Same(const Ref_140FBC8F0& t) const { return pShared == t.pShared; }

};

struct View_140FBC500
{
    char unk0x000[0x138];
    Ref_140FBC8F0 pContent;                 // 0x138
    char unk0x140[4];
    int n144;                               // 0x144
};
bool sub_0000000140FBC6A0(View_140FBC500* pView, Shared_0000000140614050* pContent);   // 0x0000000140FBC6A0
// iblis: differs this caller tests what comes back

// Gives the view's content, making one of the kind it asks for when there is none; no content when it can't be filled.
// 0x0000000140FBC8F0
Content_140FBC8F0* sub_0000000140FBC8F0(View_140FBC500* pView)
{
    Ref_140FBC8F0 tContent(pView->pContent);
    if (!(tContent.pShared && tContent.pShared->n18 == pView->n144))
    {
        if (pView->n144 == 0)
        {
            void* const pMemory = Allocate_140FBC8F0(0x48, 8);
            tContent = pMemory ? (Content_140FBC8F0*)sub_0000000140FEEBC0((Object_0000000140FEEBC0*)pMemory) : nullptr;
        }
    }
    if (tContent.pShared && !sub_0000000140FBC6A0(pView, tContent.pShared))
    {
        sub_000000014061D0E0((SharedRef_0000000140614050*)&pView->pContent, nullptr);
        return nullptr;
    }
    pView->pContent = tContent;
    return tContent.pShared;
}
