// Answer to a connection attempt from the main menu: a failure shows its own text or the "can't connect to server" box
// and resets the menu's state, then the account query is started again. An answer that was cancelled does nothing.
struct StringView_0000000140077380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_0000000140077380() {}
    StringView_0000000140077380(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
const char* StrGetStringByKey(const StringView_0000000140077380& tKey);   // 0x0000000140477D70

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

struct Message_140485C70
{
    int nId;                                // 0x00
    unsigned char nFlag;                    // 0x04
    unsigned char b05;                      // 0x05
    unsigned char b06;                      // 0x06
    const char* pszText;                    // 0x08
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_140485C70 { virtual void Destroy(unsigned int nFlags); };
extern void* g_00000001416498D0[];   // 0x00000001416498D0

// A small-buffer callable: bit 0 of its first word marks a heap object, otherwise the object sits inline.
struct Callback_14047ABE0
{
    unsigned long long nValue;              // 0x00
    char aInline[0x20];                     // 0x08

    Callback_14047ABE0() { nValue = (unsigned long long)g_00000001416498D0; }
    Target_140485C70* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (Target_140485C70*)(nValue & ~1ull) : (Target_140485C70*)this;
    }
    ~Callback_14047ABE0()
    {
        Target_140485C70* pTarget = Get();
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
void sub_000000014047ABE0(Callback_14047ABE0* pCallback);   // 0x000000014047ABE0

extern int g_0000000141C814A4;   // 0x0000000141C814A4

// 0x0000000140485C70
void sub_0000000140485C70(void* pThis, const Message_140485C70* pMessage)
{
    if (pMessage->b06)
        return;
    if (!pMessage->nFlag)
    {
        if (pMessage->pszText)
        {
            MessageOptions_140CC7CC0 tOptions;
            StringView_0000000140077380 tKey("strOk", 5);
            const char* const pButton = StrGetStringByKey(tKey);
            sub_00000001405E6BF0(pMessage->pszText, (void*)pButton, &tOptions);
        }
        else
        {
            MessageOptions_140CC7CC0 tOptions;
            StringView_0000000140077380 tKey("strOk", 5);
            const char* const pButton = StrGetStringByKey(tKey);
            tKey = StringView_0000000140077380("strcantconnectserver", 0x14);
            const char* const pText = StrGetStringByKey(tKey);
            sub_00000001405E6BF0(pText, (void*)pButton, &tOptions);
        }
        g_0000000141C814A4 = 0;
    }
    {
        Callback_14047ABE0 tCallback;
        sub_000000014047ABE0(&tCallback);
    }
}
