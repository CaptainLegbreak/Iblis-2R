// Returns the type's name as a shared wide string: "DoubleCurve".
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

struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

struct SharedString_140F7FAA0 : SharedRef_0000000140614050
{
    SharedString_140F7FAA0() { pShared = nullptr; }
    SharedString_140F7FAA0(SharedString_140F7FAA0&& tOther) { pShared = tOther.pShared; tOther.pShared = nullptr; }
    SharedString_140F7FAA0(const wchar_t* szText, unsigned int nLength);   // 0x00000001407FC850
    ~SharedString_140F7FAA0()
    {
        Shared_0000000140614050* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
    SharedString_140F7FAA0& operator=(SharedString_140F7FAA0&& tOther)
    {
        Shared_0000000140614050* pMine = pShared;
        Shared_0000000140614050* pTheirs = tOther.pShared;
        tOther.pShared = pMine;
        pShared = pTheirs;
        sub_000000014061D0E0(&tOther, nullptr);
        return *this;
    }
};

inline unsigned int Length_140F7FAA0(const wchar_t* szText)
{
    unsigned int n = 0;
    while (szText[n])
        ++n;
    return n;
}

struct Type_140F7FAA0
{
    SharedString_140F7FAA0 GetName() const;
};

// 0x0000000140F7FAA0
SharedString_140F7FAA0 Type_140F7FAA0::GetName() const
{
    SharedString_140F7FAA0 tName;
    const wchar_t* szName = L"DoubleCurve";
    SharedString_140F7FAA0 tTemp(szName, Length_140F7FAA0(szName));
    tName = static_cast<SharedString_140F7FAA0&&>(tTemp);
    return tName;
}
