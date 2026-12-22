extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};

// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

// A counted reference to a shared object.
struct Ref_140FAF230 : SharedRef_0000000140614050
{
    Ref_140FAF230() { pShared = nullptr; }
    Ref_140FAF230(const Ref_140FAF230& tOther);
    ~Ref_140FAF230()
    {
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            Shared_0000000140614050* p = pShared;
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
    void Swap(Ref_140FAF230& tOther)
    {
        Shared_0000000140614050* p = pShared;
        pShared = tOther.pShared;
        tOther.pShared = p;
    }
};

// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) Ref_140FAF230 sub_00000001407FC850(const wchar_t* pText, int nLength);   // 0x00000001407FC850

extern const wchar_t g_00000001417B7E18[];   // 0x00000001417B7E18

struct Owner_140FAF230
{
    Ref_140FAF230 GetText() const;
};

// Returns a shared string made from the fixed text.
// 0x0000000140FAF230
Ref_140FAF230 Owner_140FAF230::GetText() const
{
    Ref_140FAF230 tResult;
    unsigned int nLength = 0;
    do
        ++nLength;
    while (g_00000001417B7E18[nLength]);
    Ref_140FAF230 tMade = sub_00000001407FC850(g_00000001417B7E18, (int)nLength);
    tResult.Swap(tMade);
    sub_000000014061D0E0(&tMade, nullptr);
    return tResult;
}
