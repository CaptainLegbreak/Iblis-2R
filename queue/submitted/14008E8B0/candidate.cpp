// Shows the "can't connect to server" message box with an OK button and no callback, then sends the owner's
// listener a message built from the owner's id and flag.
#include <cstring>
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// non-original: an argument that goes through a small class with a copy constructor of its own. The call's order of work follows from it.
template<class T> struct ArgClass_14008E8B0
{
    T value;
    __forceinline ArgClass_14008E8B0(const ArgClass_14008E8B0& tOther) : value(tOther.value) {}
};
template<class T> __forceinline T CopyArg_14008E8B0(const T& value) { return ArgClass_14008E8B0<T>((const ArgClass_14008E8B0<T>&)value).value; }
struct StringView_1401EB9D0
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50

class Heap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void free(void* p);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
// iblis: differs the same object under the type this unit uses

// An empty button callback: no target, and its storage is freed through the UI heap if one was allocated.
struct Callback_14008E8B0
{
    void* p00;                              // 0x00
    unsigned long long n08;                 // 0x08
    void* pHeap;                            // 0x10
    bool bEmpty;                            // 0x18

    Callback_14008E8B0() : p00(nullptr), n08(0), pHeap(nullptr), bEmpty(true) {}
    ~Callback_14008E8B0()
    {
        if (pHeap)
            ((Heap*)g_0000000141A87F18)->free(pHeap);
    }
};
struct MessageOptions_140D4BA40;
void sub_0000000140656520(const char* szText, void* pButton, MessageOptions_140D4BA40* pOptions);   // 0x0000000140656520

struct Message_14008E8B0
{
    int nId;                                // 0x00
    unsigned char nFlag;                    // 0x04
    unsigned char b05;                      // 0x05
    unsigned char b06;                      // 0x06
    void* p08;                              // 0x08
};

struct Listener_14008E8B0
{
    virtual void Slot0();
    virtual void Handle(Message_14008E8B0* pMessage);
};

union Tagged_14008E8B0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct Source_14008E8B0
{
    char unk0x00[8];
    int nId;                                // 0x08
};

struct Owner_14008E8B0
{
    char unk0x00[8];
    Source_14008E8B0* pSource;              // 0x08
    unsigned char nFlag;                    // 0x10
    char unk0x11[7];
    Tagged_14008E8B0 tListener;             // 0x18
};

// 0x000000014008E8B0
void sub_000000014008E8B0(Owner_14008E8B0* pThis)
{
    StringView_1401EB9D0 tName = { "strOk", 5 };
    {
        Callback_14008E8B0 tCallback;
        void* pButton = sub_00000001404C3C50(&tName);
        tName = { "strcantconnectserver", 0x14 };
        sub_0000000140656520((const char*)CopyArg_14008E8B0(sub_00000001404C3C50(&tName)), pButton, reinterpret_cast<MessageOptions_140D4BA40*>(&tCallback));
    }
    Message_14008E8B0 tMessage;
    tMessage.nId = pThis->pSource->nId;
    tMessage.nFlag = pThis->nFlag;
    tMessage.b05 = 0;
    tMessage.b06 = 1;
    tMessage.p08 = nullptr;
    Listener_14008E8B0* pListener = pThis->tListener.bHeap ? (Listener_14008E8B0*)(pThis->tListener.nValue & ~1ull) : (Listener_14008E8B0*)&pThis->tListener;
    pListener->Handle(&tMessage);
    // non-original: a check that leaves no code. It makes the value count as used once more, which decides its register.
    if (tMessage.b05) _ReadWriteBarrier();
}
