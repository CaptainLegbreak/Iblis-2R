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
struct String_1407E4900;
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
struct Reader_140801E70;
char* sub_0000000140801F00(Reader_140801E70* pThis, unsigned int* pSize);   // 0x0000000140801F00

inline void Release_1407F16F0(Shared_0000000140614050* pOld)
{
    if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
    {
        pOld->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pOld, 0);
        else
            sub_00000001407E3030(pOld, 0);
    }
}

struct Text_1407F16F0
{
    SharedRef_0000000140614050 tRef;

    Text_1407F16F0() { tRef.pShared = 0; }
    explicit Text_1407F16F0(const char* pText);   // 0x00000001407E4900
    Text_1407F16F0& operator=(Text_1407F16F0&& tOther)
    {
        Shared_0000000140614050* pMine = tRef.pShared;
        tRef.pShared = tOther.tRef.pShared;
        tOther.tRef.pShared = pMine;
        sub_000000014061D0E0(&tOther.tRef, 0);
        return *this;
    }
    ~Text_1407F16F0() { Release_1407F16F0(tRef.pShared); }
};

struct SharedText_1407F16F0 : Shared_0000000140614050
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

struct Name_1407F16F0
{
    SharedText_1407F16F0* pText;
};

struct IStream_1407F16F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Close();
};

struct Reader_1407F16F0 : Shared_0000000140614050
{
    IStream_1407F16F0 tStream;              // 0x10
};

struct ReaderRef_1407F16F0
{
    Reader_1407F16F0* p;
    ~ReaderRef_1407F16F0() { Release_1407F16F0(p); }
};

struct Loader_1407F16F0;
typedef ReaderRef_1407F16F0* (*Open_1407F16F0)(Loader_1407F16F0* pThis, ReaderRef_1407F16F0* pResult, const Text_1407F16F0* pName, void* pContext, bool bFlag);
struct LoaderFuncs_1407F16F0
{
    void* pSlot0;
    void* pSlot1;
    Open_1407F16F0 pfnOpen;
};
struct Loader_1407F16F0
{
    const LoaderFuncs_1407F16F0* pFuncs;

    char* sub_00000001407F16F0(const Name_1407F16F0& tName, unsigned int* pSize, bool bFlag);
};

// 0x00000001407F16F0
char* Loader_1407F16F0::sub_00000001407F16F0(const Name_1407F16F0& tName, unsigned int* pSize, bool bFlag)
{
    unsigned int nSize;
    Open_1407F16F0 pfnOpen = pFuncs->pfnOpen;
    Text_1407F16F0 tText;
    if (tName.pText)
    {
        const char* pText = tName.pText->GetText();
        if (pText && *pText)
            tText = Text_1407F16F0(pText);
    }
    ReaderRef_1407F16F0 tReader;
    pfnOpen(this, &tReader, &tText, nullptr, bFlag);
    if (!tReader.p)
        return nullptr;
    char* pData = sub_0000000140801F00((Reader_140801E70*)tReader.p, pSize ? pSize : &nSize);
    tReader.p->tStream.Close();
    return pData;
}
