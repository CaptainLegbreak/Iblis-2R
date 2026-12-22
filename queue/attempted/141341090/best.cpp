// Hands a message to a listener that is held weakly: when the listener is gone its owner is told, otherwise it gets a
// copy of the message and the buffer it belongs to.
#include <intrin.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Text_141341090
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10: negative when pData is the local buffer
    char aBuffer[16];                       // 0x18

    __forceinline Text_141341090(const Text_141341090& t) { sub_000000014005CDA0((String_140035890*)this, t.pData, t.nSize); }
    __forceinline ~Text_141341090()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct Message_141341090
{
    int nCode;                              // 0x00
    Text_141341090 tText;                   // 0x08
    int n30;                                // 0x30
    short n34;                              // 0x34
};
struct Buffer_141341090
{
    void* pData;                            // 0x00
    char unk0x08[0x8];
    unsigned int nSize;                     // 0x10
};
struct Control_141341090
{
    virtual void v0();
    virtual void v1();
    virtual void Dispose();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    __forceinline bool Lock()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};
struct Listener_141341090
{
    virtual void v0();
    virtual void OnMessage(Message_141341090 tMessage, void* pData, unsigned long long nSize);
};
struct Strong_141341090
{
    Listener_141341090* p;
    Control_141341090* pControl;

    __forceinline ~Strong_141341090()
    {
        if (pControl && _InterlockedExchangeAdd(&pControl->nUses, -1) == 1)
        {
            pControl->Dispose();
            if (_InterlockedExchangeAdd(&pControl->nWeaks, -1) - 1 == 0)
                pControl->DeleteThis();
        }
    }
};
struct Weak_141341090
{
    Listener_141341090* p;                  // 0x00
    Control_141341090* pControl;            // 0x08

    __forceinline Strong_141341090 Lock() const
    {
        Strong_141341090 t;
        t.p = nullptr;
        t.pControl = pControl;
        if (t.pControl)
        {
            if (t.pControl->Lock())
                t.p = p;
            else
                t.pControl = nullptr;
        }
        return t;
    }
};
struct Sender_141341090
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void OnExpired();
    char unk0x08[0x20];
    Weak_141341090 tListener;               // 0x28

    void Send(const Buffer_141341090* pBuffer, Message_141341090 tMessage);
};

// 0x0000000141341090
void Sender_141341090::Send(const Buffer_141341090* pBuffer, Message_141341090 tMessage)
{
    const Strong_141341090 t = tListener.Lock();
    if (t.p)
    {
        const unsigned long long nSize = pBuffer->nSize;
        if (nSize == 0)
            return;
        typedef void (*OnMessage_t)(Listener_141341090*, Message_141341090, void*, unsigned long long);
        void* const pData = pBuffer->pData;
        const OnMessage_t pfnOnMessage = (*(OnMessage_t**)t.p)[1];
        pfnOnMessage(t.p, tMessage, pData, nSize);
        return;
    }
    OnExpired();
}
