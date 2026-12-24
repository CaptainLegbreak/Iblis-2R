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
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
struct String_1407737E0;
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
struct Reader_140790D50;
char* sub_0000000140790DE0(Reader_140790D50* pThis, unsigned int* pSize);   // 0x0000000140790DE0

inline void Release_1407805D0(Shared_00000001405A5060* pOld)
{
    if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
    {
        pOld->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pOld, 0);
        else
            sub_0000000140771F10(pOld, 0);
    }
}

struct Text_1407805D0
{
    SharedRef_00000001405A5060 tRef;

    Text_1407805D0() { tRef.pShared = 0; }
    explicit Text_1407805D0(const char* pText);   // 0x00000001407737E0
    Text_1407805D0& operator=(Text_1407805D0&& tOther)
    {
        Shared_00000001405A5060* pMine = tRef.pShared;
        tRef.pShared = tOther.tRef.pShared;
        tOther.tRef.pShared = pMine;
        sub_00000001405AD780(&tOther.tRef, 0);
        return *this;
    }
    ~Text_1407805D0() { Release_1407805D0(tRef.pShared); }
};

struct SharedText_1407805D0 : Shared_00000001405A5060
{
    int nLength;                            // 0x10
    char aUnk14[0xC];                       // 0x14
    union                                   // 0x20
    {
        const char* pFar;
        char aNear[1];
    };

    const char* GetText() const { return nLength < 0 ? pFar : aNear; }
};

struct Name_1407805D0
{
    SharedText_1407805D0* pText;
};

struct IStream_1407805D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Close();
};

struct Reader_1407805D0 : Shared_00000001405A5060
{
    IStream_1407805D0 tStream;              // 0x10
};

struct ReaderRef_1407805D0
{
    Reader_1407805D0* p;
    ~ReaderRef_1407805D0() { Release_1407805D0(p); }
};

struct Loader_1407805D0;
typedef ReaderRef_1407805D0* (*Open_1407805D0)(Loader_1407805D0* pThis, ReaderRef_1407805D0* pResult, const Text_1407805D0* pName, void* pContext, bool bFlag);
struct LoaderFuncs_1407805D0
{
    void* pSlot0;
    void* pSlot1;
    Open_1407805D0 pfnOpen;
};
struct Loader_1407805D0
{
    const LoaderFuncs_1407805D0* pFuncs;

    char* sub_00000001407805D0(const Name_1407805D0& tName, unsigned int* pSize, bool bFlag);
};

// 0x00000001407805D0
char* Loader_1407805D0::sub_00000001407805D0(const Name_1407805D0& tName, unsigned int* pSize, bool bFlag)
{
    unsigned int nSize;
    Open_1407805D0 pfnOpen = pFuncs->pfnOpen;
    Text_1407805D0 tText;
    if (tName.pText)
    {
        const char* pText = tName.pText->GetText();
        if (pText && *pText)
            tText = Text_1407805D0(pText);
    }
    ReaderRef_1407805D0 tReader;
    pfnOpen(this, &tReader, &tText, nullptr, bFlag);
    if (!tReader.p)
        return nullptr;
    char* pData = sub_0000000140790DE0((Reader_140790D50*)tReader.p, pSize ? pSize : &nSize);
    tReader.p->tStream.Close();
    return pData;
}
