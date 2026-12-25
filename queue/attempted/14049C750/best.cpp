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
struct Empty2_ {};
struct MessageOptions_140CC7CC0
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    void* pBuffer;                          // 0x10
    bool bFlag;                             // 0x18

    MessageOptions_140CC7CC0(Empty2_ = Empty2_()) : n00(0), n08(0), pBuffer(nullptr), bFlag(true) {}
    ~MessageOptions_140CC7CC0()
    {
        if (pBuffer)
            ((Heap*)((char*)&g_0000000141998D18))->free(pBuffer);
    }
};
void sub_00000001405E6BF0(const char* pszText, void* pButton, MessageOptions_140CC7CC0* pOptions);   // 0x00000001405E6BF0
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    Tagged14005F1C0() {}
    Tagged14005F1C0(unsigned long long n) : nValue(n) {}
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_14049C750
{
    virtual void Destroy(int nFlags);
};
struct Empty_ {};
// What the callback starts with: the heap mark and no object.
struct Slot_14049C750
{
    unsigned long long nValue;

    Slot_14049C750(unsigned long long n) : nValue(n) {}
};
struct Callback_14047ABE0
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    Callback_14047ABE0() { Init(Tagged14005F1C0(0)); } void Init(Tagged14005F1C0 t) { tTagged.nValue = *(unsigned long long*)&t | 1; }
    ~Callback_14047ABE0()
    {
        Target_14049C750* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
    Target_14049C750* Get()
    {
        return (*(const unsigned char*)&tTagged.nValue & 1) ? (Target_14049C750*)(tTagged.nValue & ~1ull) : (Target_14049C750*)this;
    }
};
void sub_000000014047ABE0(Callback_14047ABE0* pCallback);   // 0x000000014047ABE0
struct Widget;
void sub_00000001405FADC0(Widget* pWidget, int nTab, int nFlags);   // 0x00000001405FADC0
struct Tabs_14049C750
{
    char pad000[0xDC4];
    int nTab;                               // 0xDC4
};
struct Panel_14049C750
{
    char pad000[0x170];
    Tabs_14049C750* pTabs;                   // 0x170
};
void sub_000000014049BF00(Panel_14049C750* pPanel);   // 0x000000014049BF00
struct Result_14049C750
{
    int nKind;                              // 0x00
    bool bConnected;                        // 0x04
    bool b05;                               // 0x05
    bool bCancelled;                        // 0x06
    const char* szText;                     // 0x08
};

inline void Ask() { Callback_14047ABE0 tCallback; sub_000000014047ABE0(&tCallback); }
inline bool HasText(const Result_14049C750* p) { return p->szText != nullptr; }
inline void* Text(const char* p, unsigned long long n) { StringView_1401A9400 t(p, n); return sub_0000000140477D70(&t); }
inline void Show1(const char* szText)
{
    MessageOptions_140CC7CC0 tOptions;
    StringView_1401A9400 tKey("strOk", 5);
    if (szText) { void* pButton = sub_0000000140477D70(&tKey); sub_00000001405E6BF0(szText, pButton, &tOptions); }
    else { void* pButton = sub_0000000140477D70(&tKey); tKey = StringView_1401A9400("strcantconnectserver", 0x14); void* pText = sub_0000000140477D70(&tKey); sub_00000001405E6BF0((const char*)pText, pButton, &tOptions); }
}
inline void Show2(const Result_14049C750* pResult)
{
    MessageOptions_140CC7CC0 tOptions;
    if (*reinterpret_cast<const unsigned long long*>(&pResult->szText)) { StringView_1401A9400 tKey("strOk", 5); void* pButton = sub_0000000140477D70(&tKey); sub_00000001405E6BF0(pResult->szText, pButton, &tOptions); }
    else { StringView_1401A9400 tKey("strOk", 5); void* pButton = sub_0000000140477D70(&tKey); tKey = StringView_1401A9400("strcantconnectserver", 0x14); void* pText = sub_0000000140477D70(&tKey); sub_00000001405E6BF0((const char*)pText, pButton, &tOptions); }
}
inline void Say(const char* szText) { MessageOptions_140CC7CC0 tOptions; void* p = Text("strOk", 5); sub_00000001405E6BF0(szText, p, &tOptions); }
inline void Show4(const char* szText) { if (szText) Say(szText); else { MessageOptions_140CC7CC0 tOptions; void* p = Text("strOk", 5); sub_00000001405E6BF0((const char*)Text("strcantconnectserver", 0x14), p, &tOptions); } }
// The answer to a sign-in: goes on when it worked, else back to the first page with a word on what went wrong.
// 0x000000014049C750
void sub_000000014049C750(Panel_14049C750* pThis, const Result_14049C750* pResult)
{
    if (!pResult->bCancelled)
    {
        if (pResult->nKind == 1)
        {
            if (pResult->bConnected)
            {
                {
                    Callback_14047ABE0 tCallback;
                    sub_000000014047ABE0(&tCallback);
                }
                if (pThis->pTabs->nTab == 0)
                    sub_000000014049BF00(pThis);
            }
            else
            {
                sub_00000001405FADC0(reinterpret_cast<Widget*>(pThis->pTabs), 1, 0);
                Show2(pResult);
            }
        }
    }
    else
        sub_00000001405FADC0(reinterpret_cast<Widget*>(pThis->pTabs), 1, 0);
}
