// iblis: std:c++17
#include <atomic>

struct Source_14131F260;

// The shared pointer's control block.
struct RefCount_14131F260
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;     // 0x08
    std::atomic<int> nWeaks;    // 0x0C

    bool Lock()
    {
        int nCount;
        do
        {
            nCount = nUses.load();
            if (nCount == 0)
                return false;
        } while (!nUses.compare_exchange_strong(nCount, nCount + 1));
        return true;
    }
    void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                DeleteThis();
        }
    }
};

struct WeakPtr_14131F260
{
    Source_14131F260* pObject;                  // 0x00
    RefCount_14131F260* pRep;       // 0x08
};
struct StrongPtr_14131F260
{
    Source_14131F260* pObject = nullptr;
    RefCount_14131F260* pRep = nullptr;

    StrongPtr_14131F260(const WeakPtr_14131F260& tWeak)
    {
        pRep = tWeak.pRep;
        if (pRep)
        {
            if (pRep->Lock())
                pObject = tWeak.pObject;
            else
                pRep = nullptr;
        }
    }

    ~StrongPtr_14131F260()
    {
        if (pRep)
            pRep->Release();
    }
};
struct String_1400357E0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Source_14131F260
{
    char pad00[0x50];
    int nState;                             // 0x50
    char pad54[4];
    const char* pText;                      // 0x58
    unsigned long long nLength;             // 0x60
    char pad68[0x18];
    int nValue;                             // 0x80
    unsigned short wFlags;                  // 0x84
};

// What the getter returns: a kind, a name and two values.
struct Info_14131F260
{
    int nKind;                              // 0x00
    String_1400357E0 tName;                 // 0x08
    int nValue;                             // 0x30
    unsigned short wFlags;                  // 0x34
};

struct Fallback_14131F260
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual Info_14131F260* Get(Info_14131F260* pResult);
};

struct Getter_14131F260
{
    char pad00[8];
    Fallback_14131F260* pFallback;          // 0x08
    char pad10[8];
    WeakPtr_14131F260 tSource;              // 0x18

    Info_14131F260* sub_000000014131F260(Info_14131F260* pResult);
};

// Reads the info from the source while it is alive and in state 2; otherwise asks the fallback.
// 0x000000014131F260
Info_14131F260* Getter_14131F260::sub_000000014131F260(Info_14131F260* pResult)
{
    {

        StrongPtr_14131F260 tStrong(tSource);
        Source_14131F260* pFrom = tStrong.pObject;
        if (pFrom && pFrom->nState == 2)
        {
            pResult->nKind = 2;
            sub_000000014005CDB0(&pResult->tName, pFrom->pText, pFrom->nLength);
            pResult->nValue = pFrom->nValue;
            pResult->wFlags = pFrom->wFlags;
            return pResult;
        }

    }

    pFallback->Get(pResult);
    return pResult;
}
