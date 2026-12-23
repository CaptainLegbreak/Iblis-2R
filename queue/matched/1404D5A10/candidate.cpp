// When the online character list could not be fetched (and that is still pending), shows the "get online characters
// failed" message box unless a dismissable modal or a blocking panel is already showing; then clears the pending state.
#include <cstring>
#include <new>

typedef unsigned long long size_t;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401EB9D0() {}
    StringView_1401EB9D0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50

class Heap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void free(void* p);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// An empty button callback: no target, and its storage is freed through the UI heap if one was allocated.
struct MessageOptions_140D4BA40
{
    unsigned long long n00;                             // 0x00
    unsigned long long n08;                 // 0x08
    void* pBuffer;                            // 0x10
    bool bFlag;                            // 0x18

    MessageOptions_140D4BA40() : n00(0), n08(0), pBuffer(nullptr), bFlag(true) {}
    ~MessageOptions_140D4BA40()
    {
        if (pBuffer)
            ((Heap*)((char*)&g_0000000141A87F18))->free(pBuffer);
    }
};
void sub_0000000140656520(const char* pszText, void* pButton, MessageOptions_140D4BA40* pOptions);   // 0x0000000140656520

struct Widget
{
    char pad00[0x51];
    bool visible;                           // 0x51
};
struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
extern int g_0000000141D706B0;   // 0x0000000141D706B0

// 0x00000001404D5A10
void sub_00000001404D5A10(void* pThis, const bool* pSucceeded)
{
    if (*pSucceeded || g_0000000141D706B0 != 1)
        return;
    if (g_0000000141EF6910)
    {
        Widget* pModal = sub_000000014068FC60(g_0000000141EF6910, "DismissableModal");
        if (g_0000000141EF6910)
        {
            Widget* pBlocking = sub_000000014068FC60(g_0000000141EF6910, "BlockingPanel");
            if (pBlocking && pBlocking->visible)
                goto Done;
        }
        if (pModal && pModal->visible)
            goto Done;
    }
    {
        MessageOptions_140D4BA40 tCallback;
        StringView_1401EB9D0 tKey("strOk", 5);
        void* pButton = sub_00000001404C3C50(&tKey);
        tKey = StringView_1401EB9D0("strGetOnlineCharactersFailed", 0x1c);
        void* pText = sub_00000001404C3C50(&tKey);
        sub_0000000140656520((const char*)pText, pButton, &tCallback);
    }
Done:
    g_0000000141D706B0 = 0;
}
