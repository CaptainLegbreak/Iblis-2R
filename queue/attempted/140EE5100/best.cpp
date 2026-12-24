extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Text_140EE5100
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10
    int nCapacity;                          // 0x14
    const char* pHeap;                      // 0x18
    char tInline[8];                        // 0x20

    const char* Get() const { return nLength >= 0 ? tInline : pHeap; }
    int Length() const { return nLength & 0x3FFFFFFF; }
};

struct TextRef_140EE5100
{
    Text_140EE5100* p;
    TextRef_140EE5100(const TextRef_140EE5100& o) : p(o.p) { if (p) _InterlockedIncrement(&p->nRefs); }
    ~TextRef_140EE5100()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
    int Length() const { return p ? p->Length() : 0; }
};

struct View_140EE5100
{
    TextRef_140EE5100 tText;
    void* p08;
    int nLength;
    View_140EE5100(const TextRef_140EE5100& r) : tText(r), p08(0), nLength(r.Length()) {}
};

TextRef_140EE5100 sub_000000014078BBE0(const char* pText, int nLength, int nCapacity);   // 0x000000014078BBE0

inline TextRef_140EE5100 Copy_140EE5100(const TextRef_140EE5100& tSource)
{
    const char* pChars;
    int nLength;
    if (tSource.p)
    {
        pChars = tSource.p->Get();
        nLength = tSource.p->Length();
    }
    else
    {
        pChars = 0;
        nLength = 0;
    }
    return sub_000000014078BBE0(pChars, nLength, nLength);
}

struct Source_140EE5100
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50();
    virtual TextRef_140EE5100 GetText();     // 0x58
    View_140EE5100 GetView();
};

// 0x0000000140EE5100
View_140EE5100 Source_140EE5100::GetView()
{
    return View_140EE5100(Copy_140EE5100(GetText()));
}
