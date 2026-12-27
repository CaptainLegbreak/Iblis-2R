// Shows the "can't connect to server" message box with an OK button and no callback, then sends the owner's
// listener a message built from the owner's id and flag.
#include <cstring>
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// non-original: an argument that goes through a small class with a copy constructor of its own. The call's order of work follows from it.
template<class T> struct ArgClass_14007EE30
{
    T value;
    __forceinline ArgClass_14007EE30(const ArgClass_14007EE30& tOther) : value(tOther.value) {}
};
template<class T> __forceinline T CopyArg_14007EE30(const T& value) { return ArgClass_14007EE30<T>((const ArgClass_14007EE30<T>&)value).value; }
struct StringView_1401A9400
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70

class Heap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void free(void* p);
};
extern char g_0000000141998D18[];   // 0x0000000141998D18
// iblis: differs the same object under the type this unit uses

// An empty button callback: no target, and its storage is freed through the UI heap if one was allocated.
struct Callback_14007EE30
{
    void* p00;                              // 0x00
    unsigned long long n08;                 // 0x08
    void* pHeap;                            // 0x10
    bool bEmpty;                            // 0x18

    Callback_14007EE30() : p00(nullptr), n08(0), pHeap(nullptr), bEmpty(true) {}
    ~Callback_14007EE30()
    {
        if (pHeap)
            ((Heap*)g_0000000141998D18)->free(pHeap);
    }
};
struct MessageOptions_140CC7CC0;
void sub_00000001405E6BF0(const char* szText, void* pButton, MessageOptions_140CC7CC0* pOptions);   // 0x00000001405E6BF0

struct Message_14007EE30
{
    int nId;                                // 0x00
    unsigned char nFlag;                    // 0x04
    unsigned char b05;                      // 0x05
    unsigned char b06;                      // 0x06
    void* p08;                              // 0x08
};

struct Listener_14007EE30
{
    virtual void Slot0();
    virtual void Handle(Message_14007EE30* pMessage);
};

union Tagged_14007EE30
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct Source_14007EE30
{
    char unk0x00[8];
    int nId;                                // 0x08
};

struct Owner_14007EE30
{
    char unk0x00[8];
    Source_14007EE30* pSource;              // 0x08
    unsigned char nFlag;                    // 0x10
    char unk0x11[7];
    Tagged_14007EE30 tListener;             // 0x18
};

// 0x000000014007EE30
void sub_000000014007EE30(Owner_14007EE30* pThis)
{
    StringView_1401A9400 tName = { "strOk", 5 };
    {
        Callback_14007EE30 tCallback;
        void* pButton = sub_0000000140477D70(&tName);
        tName = { "strcantconnectserver", 0x14 };
        sub_00000001405E6BF0((const char*)CopyArg_14007EE30(sub_0000000140477D70(&tName)), pButton, reinterpret_cast<MessageOptions_140CC7CC0*>(&tCallback));
    }
    Message_14007EE30 tMessage;
    tMessage.nId = pThis->pSource->nId;
    tMessage.nFlag = pThis->nFlag;
    tMessage.b05 = 0;
    tMessage.b06 = 1;
    tMessage.p08 = nullptr;
    Listener_14007EE30* pListener = pThis->tListener.bHeap ? (Listener_14007EE30*)(pThis->tListener.nValue & ~1ull) : (Listener_14007EE30*)&pThis->tListener;
    pListener->Handle(&tMessage);
    // non-original: a check that leaves no code. It makes the value count as used once more, which decides its register.
    if (tMessage.b05) _ReadWriteBarrier();
}
