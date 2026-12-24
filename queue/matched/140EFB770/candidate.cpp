// Ported by tools/clone_port.py from the verified 0x0000000140F31B70 (Object_140EFB770::GetName): the same code once relocations are masked.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_00000001405A5060;
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_000000014078B730(SharedRef_00000001405A5060* pRef, const wchar_t* szText, unsigned int nLength);   // 0x000000014078B730

__forceinline unsigned int Length_140F31B70(const wchar_t* szText)
{
    unsigned int nLength = 0;
    while (szText[nLength])
        ++nLength;
    return nLength;
}

// A counted reference to a shared string.
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;

    __forceinline static void Delete_140F31B70(Shared_00000001405A5060* pMemory)
    {
        pMemory->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pMemory, 0);
        else
            sub_0000000140771F10(pMemory, 0);
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            Delete_140F31B70(pShared);
    }
    __forceinline SharedRef_00000001405A5060() : pShared(nullptr) {}
    __forceinline SharedRef_00000001405A5060(const wchar_t* szText, unsigned int nLength) { sub_000000014078B730(this, szText, nLength); }
    __forceinline SharedRef_00000001405A5060(const SharedRef_00000001405A5060& tOther) : pShared(tOther.pShared) {}
    __forceinline ~SharedRef_00000001405A5060()
    {
        if (pShared)
            Release();
    }
    __forceinline void Assign(const wchar_t* szText)
    {
        SharedRef_00000001405A5060 tNew(szText, Length_140F31B70(szText));
        Shared_00000001405A5060* pOld = pShared;
        pShared = tNew.pShared;
        tNew.pShared = pOld;
        sub_00000001405AD780(&tNew, nullptr);
    }
    __forceinline void Set(const wchar_t* szText) { *this = SharedRef_00000001405A5060(szText, Length_140F31B70(szText)); }
    __forceinline SharedRef_00000001405A5060& operator=(SharedRef_00000001405A5060&& tOther)
    {
        Shared_00000001405A5060* pNew = tOther.pShared;
        tOther.pShared = pShared;
        pShared = pNew;
        sub_00000001405AD780(&tOther, nullptr);
        return *this;
    }
};

__forceinline SharedRef_00000001405A5060 Make_140F31B70(const wchar_t* szText) { return SharedRef_00000001405A5060(szText, Length_140F31B70(szText)); }
struct Text_140F31B70
{
    const wchar_t* szText;
    unsigned int nLength;
    __forceinline Text_140F31B70(const wchar_t* sz) : szText(sz), nLength(Length_140F31B70(sz)) {}
    __forceinline SharedRef_00000001405A5060 Make() const { return SharedRef_00000001405A5060(szText, nLength); }
};
struct Wide_140F31B70 { SharedRef_00000001405A5060 tRef; void* pOther; };
__forceinline void Fill_140F31B70(SharedRef_00000001405A5060& tName, const wchar_t* szText) { tName = SharedRef_00000001405A5060(szText, Length_140F31B70(szText)); }
__forceinline SharedRef_00000001405A5060 Get2_140F31B70(const wchar_t* szText) { SharedRef_00000001405A5060 tName; tName = Make_140F31B70(szText); return tName; }
struct Object_140EFB770
{
    SharedRef_00000001405A5060 sub_0000000140EFB770();
};

// Returns this class's name.
// 0x0000000140EFB770
SharedRef_00000001405A5060 Object_140EFB770::sub_0000000140EFB770()
{
    SharedRef_00000001405A5060 tName;
    tName.Assign(L"DoubleCurve");
    return tName;
}
