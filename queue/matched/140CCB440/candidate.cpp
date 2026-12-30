// Shows the two tabs of a pair of panels the way they stand: the chosen one lit and its page visible. When the pair can't be
// switched yet it acts as a click on the tab that stays, and tells the player why if there is a text for it.
#include <cstring>

struct Owner_140CCB600;
struct Object;
struct Tab_140CCB440;
struct TabVtbl_140CCB440
{
    void* aUnk00[0x13];
    void (*pfnOnClick)(Tab_140CCB440* pThis, unsigned long long nWhere);   // 0x98
};
#pragma pack(push, 4)
struct Tab_140CCB440
{
    TabVtbl_140CCB440* pVtbl;               // 0x00
    char aUnk08[0x53C];
    unsigned long long tWhere;              // 0x544
    char aUnk54C[0x53C];
    bool bAlternate;                        // 0xA88
};
#pragma pack(pop)
struct Page_140CCB440
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20();
    virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48();
    virtual void SetVisible(bool bVisible);   // 0x50
};
struct Pair_140CCB440
{
    char aUnk00[0x8];
    Tab_140CCB440* pFirst;                  // 0x08
    Tab_140CCB440* pSecond;                 // 0x10
    const char* pszMessage;                 // 0x18
    char aUnk20[0x10];
    Page_140CCB440* pFirstPage;             // 0x30
    Page_140CCB440* pSecondPage;            // 0x38
    bool bFirst;                            // 0x40
    bool bReady;                            // 0x41
};
void sub_000000014060C1B0(Object* pObject, unsigned char nMode);   // 0x000000014060C1B0
void sub_0000000140CCB600(Owner_140CCB600* pOwner);   // 0x0000000140CCB600

struct StringView_0000000140077380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline StringView_0000000140077380(const char* sz) { Set(sz); }
    __forceinline void Set(const char* sz)
    {
        pData = sz;
        const unsigned long long n = *sz ? strlen(sz) : 0;
        nSize = n;
    }
};
const char* StrGetStringByKey(const StringView_0000000140077380& tName);   // 0x0000000140477D70

class Heap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void free(void* p);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// An empty button callback: no target, and its storage is freed through the UI heap if one was allocated.
struct MessageOptions_140CC7CC0
{
    unsigned long long n00;                             // 0x00
    unsigned long long n08;                 // 0x08
    void* pBuffer;                            // 0x10
    bool bFlag;                            // 0x18

    MessageOptions_140CC7CC0() : n00(0), n08(0), pBuffer(nullptr), bFlag(true) {}
    ~MessageOptions_140CC7CC0()
    {
        if (pBuffer)
            ((Heap*)((char*)&g_0000000141998D18))->free(pBuffer);
    }
};
void sub_00000001405E6BF0(const char* pszText, void* pButton, MessageOptions_140CC7CC0* pOptions);   // 0x00000001405E6BF0

static __forceinline void SetLook(Tab_140CCB440* pTab, bool bLit) { sub_000000014060C1B0(reinterpret_cast<Object*>(pTab), bLit); }
static __forceinline void Click(Tab_140CCB440* pTab)
{
    void (*pfnOnClick)(Tab_140CCB440*, unsigned long long) = pTab->pVtbl->pfnOnClick;
    pfnOnClick(pTab, pTab->tWhere);
}
static __forceinline void ClickOther(Pair_140CCB440* pPair)
{
    SetLook(pPair->pFirst, pPair->bFirst);
    SetLook(pPair->pSecond, !pPair->pFirst->bAlternate);
    if (pPair->bFirst)
    {
        Click(pPair->pFirst);
        return;
    }
    Click(pPair->pSecond);
}

// 0x0000000140CCB440
void sub_0000000140CCB440(Pair_140CCB440* pPair)
{
    if (pPair->bFirst && pPair->bReady)
    {
        if (pPair->pFirst->bAlternate)
        {
            SetLook(pPair->pFirst, false);
            SetLook(pPair->pSecond, true);
            if (pPair->pFirstPage && pPair->pSecondPage)
            {
                pPair->pFirstPage->SetVisible(false);
                pPair->pSecondPage->SetVisible(true);
            }
        }
        else
        {
            SetLook(pPair->pFirst, true);
            SetLook(pPair->pSecond, false);
            if (pPair->pFirstPage && pPair->pSecondPage)
            {
                pPair->pFirstPage->SetVisible(true);
                pPair->pSecondPage->SetVisible(false);
            }
        }
    }
    else
    {
        ClickOther(pPair);
        if (pPair->pszMessage)
        {
            MessageOptions_140CC7CC0 tOptions;
            StringView_0000000140077380 tKey("strOk");
            const char* pButton = StrGetStringByKey(tKey);
            tKey.Set(pPair->pszMessage);
            const char* pText = StrGetStringByKey(tKey);
            sub_00000001405E6BF0(pText, const_cast<char*>(pButton), &tOptions);
        }
    }
    sub_0000000140CCB600(reinterpret_cast<Owner_140CCB600*>(pPair));
}
