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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401A9400() {}
    StringView_1401A9400(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70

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

struct Widget
{
    char pad00[0x51];
    bool visible;                           // 0x51
};
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
extern int g_0000000141C814A4;   // 0x0000000141C814A4

// 0x00000001404892F0
void sub_00000001404892F0(void* pThis, const bool* pSucceeded)
{
    if (*pSucceeded || g_0000000141C814A4 != 1)
        return;
    if (g_0000000141E076A8)
    {
        Widget* pModal = sub_0000000140620140(g_0000000141E076A8, "DismissableModal");
        if (g_0000000141E076A8)
        {
            Widget* pBlocking = sub_0000000140620140(g_0000000141E076A8, "BlockingPanel");
            if (pBlocking && pBlocking->visible)
                goto Done;
        }
        if (pModal && pModal->visible)
            goto Done;
    }
    {
        MessageOptions_140CC7CC0 tCallback;
        StringView_1401A9400 tKey("strOk", 5);
        void* pButton = sub_0000000140477D70(&tKey);
        tKey = StringView_1401A9400("strGetOnlineCharactersFailed", 0x1c);
        void* pText = sub_0000000140477D70(&tKey);
        sub_00000001405E6BF0((const char*)pText, pButton, &tCallback);
    }
Done:
    g_0000000141C814A4 = 0;
}
