#include <atomic>
#include <intrin.h>
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Body_140800140
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int nUnknown0C;                         // 0x0C
    int nCapacity;                          // 0x10: negative when the characters live on the heap
    char aUnknown14[0x20 - 0x14];
    char aInline[8];                        // 0x20: the characters, or the heap pointer to them

    const char* Chars()
    {
        const char* sz = aInline;
        if (nCapacity < 0)
            sz = *(const char* const*)sz;
        return sz;
    }
};
// A counted string.
struct Ref_140800140
{
    Body_140800140* pBody;

    Ref_140800140(const Ref_140800140& tOther) : pBody(tOther.pBody)
    {
        if (pBody)
            ++*(std::atomic<int>*)(&pBody->nRefs);
    }
    ~Ref_140800140()
    {
        Body_140800140* pLast = pBody;
        if (pLast && ((*(std::atomic<int>*)(&pLast->nRefs))--) == 1)
        {
            pLast->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pLast, 0);
            else
                sub_00000001407E3030(pLast, 0);
        }
    }
    const char* Chars() const { return pBody ? pBody->Chars() : nullptr; }
    char* Unshare();
};
void sub_00000001407E4FE0(Ref_140800140* pString);   // 0x00000001407E4FE0
void sub_00000001407F01C0(const char* sz);   // 0x00000001407F01C0
void sub_00000001407E4C80(Ref_140800140* pString);   // 0x00000001407E4C80

// The characters to write to, once no one else shares them.
inline char* Ref_140800140::Unshare()
{
    if (!(pBody > nullptr))
        return nullptr;
    sub_00000001407E4FE0(this);
    return (char*)pBody->Chars();
}
inline void Normalize_140800140(Ref_140800140& tName)
{
    const char* sz = tName.Chars();
    if (sz > 0 && *sz)
    {
        sub_00000001407F01C0(tName.Unshare());
        sub_00000001407E4C80(&tName);
    }
}

struct Result_140800140
{
    void* p;
};
struct Manager_140800140;
struct ManagerVtbl_140800140
{
    void* aSlots[24];
    Result_140800140* (*pfnFind)(Manager_140800140* pThis, Result_140800140* pResult, Ref_140800140* pName, int nFlags, void* pContext);   // 0xC0
};
struct Manager_140800140
{
    const ManagerVtbl_140800140* pVtbl;
};

// Finds by name: brings a copy of the name into its settled form, then asks the manager (slot 24).
// 0x0000000140800140
Result_140800140* sub_0000000140800140(Manager_140800140* pManager, Result_140800140* pResult, const Ref_140800140& tWanted, int nFlags, void* pContext)
{
    Ref_140800140 tName(tWanted);
    Normalize_140800140(tName);
    pManager->pVtbl->pfnFind(pManager, pResult, &tName, nFlags, pContext);
    return pResult;
}
