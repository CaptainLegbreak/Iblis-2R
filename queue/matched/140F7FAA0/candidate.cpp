// Ported by tools/clone_port.py from the verified 0x0000000140FB5EA0 (Object_140F7FAA0::GetName): the same code once relocations are masked.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140614050;
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_00000001407FC850(SharedRef_0000000140614050* pRef, const wchar_t* szText, unsigned int nLength);   // 0x00000001407FC850

__forceinline unsigned int Length_140FB5EA0(const wchar_t* szText)
{
    unsigned int nLength = 0;
    while (szText[nLength])
        ++nLength;
    return nLength;
}

// A counted reference to a shared string.
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;

    __forceinline static void Delete_140FB5EA0(Shared_0000000140614050* pMemory)
    {
        pMemory->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pMemory, 0);
        else
            sub_00000001407E3030(pMemory, 0);
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            Delete_140FB5EA0(pShared);
    }
    __forceinline SharedRef_0000000140614050() : pShared(nullptr) {}
    __forceinline SharedRef_0000000140614050(const wchar_t* szText, unsigned int nLength) { sub_00000001407FC850(this, szText, nLength); }
    __forceinline SharedRef_0000000140614050(const SharedRef_0000000140614050& tOther) : pShared(tOther.pShared) {}
    __forceinline ~SharedRef_0000000140614050()
    {
        if (pShared)
            Release();
    }
    __forceinline void Assign(const wchar_t* szText)
    {
        SharedRef_0000000140614050 tNew(szText, Length_140FB5EA0(szText));
        Shared_0000000140614050* pOld = pShared;
        pShared = tNew.pShared;
        tNew.pShared = pOld;
        sub_000000014061D0E0(&tNew, nullptr);
    }
    __forceinline void Set(const wchar_t* szText) { *this = SharedRef_0000000140614050(szText, Length_140FB5EA0(szText)); }
    __forceinline SharedRef_0000000140614050& operator=(SharedRef_0000000140614050&& tOther)
    {
        Shared_0000000140614050* pNew = tOther.pShared;
        tOther.pShared = pShared;
        pShared = pNew;
        sub_000000014061D0E0(&tOther, nullptr);
        return *this;
    }
};

__forceinline SharedRef_0000000140614050 Make_140FB5EA0(const wchar_t* szText) { return SharedRef_0000000140614050(szText, Length_140FB5EA0(szText)); }
struct Text_140FB5EA0
{
    const wchar_t* szText;
    unsigned int nLength;
    __forceinline Text_140FB5EA0(const wchar_t* sz) : szText(sz), nLength(Length_140FB5EA0(sz)) {}
    __forceinline SharedRef_0000000140614050 Make() const { return SharedRef_0000000140614050(szText, nLength); }
};
struct Wide_140FB5EA0 { SharedRef_0000000140614050 tRef; void* pOther; };
__forceinline void Fill_140FB5EA0(SharedRef_0000000140614050& tName, const wchar_t* szText) { tName = SharedRef_0000000140614050(szText, Length_140FB5EA0(szText)); }
__forceinline SharedRef_0000000140614050 Get2_140FB5EA0(const wchar_t* szText) { SharedRef_0000000140614050 tName; tName = Make_140FB5EA0(szText); return tName; }
struct Object_140F7FAA0
{
    SharedRef_0000000140614050 sub_0000000140F7FAA0();
};

// Returns this class's name.
// 0x0000000140F7FAA0
SharedRef_0000000140614050 Object_140F7FAA0::sub_0000000140F7FAA0()
{
    SharedRef_0000000140614050 tName;
    tName.Assign(L"DoubleCurve");
    return tName;
}
