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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Text_1412BA5F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10: negative when pData is the local buffer
    char aBuffer[16];                       // 0x18

    __forceinline Text_1412BA5F0(const Text_1412BA5F0& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
    __forceinline ~Text_1412BA5F0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct Message_1412BA5F0
{
    int nCode;                              // 0x00
    Text_1412BA5F0 tText;                   // 0x08
    int n30;                                // 0x30
    short n34;                              // 0x34
};
struct Buffer_1412BA5F0
{
    void* pData;                            // 0x00
    char unk0x08[0x8];
    unsigned int nSize;                     // 0x10
};
struct Control_1412BA5F0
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
struct Listener_1412BA5F0
{
    virtual void v0();
    virtual void OnMessage(Message_1412BA5F0 tMessage, void* pData, unsigned long long nSize);
};
struct Strong_1412BA5F0
{
    Listener_1412BA5F0* p;
    Control_1412BA5F0* pControl;

    __forceinline ~Strong_1412BA5F0()
    {
        if (pControl && _InterlockedExchangeAdd(&pControl->nUses, -1) == 1)
        {
            pControl->Dispose();
            if (_InterlockedExchangeAdd(&pControl->nWeaks, -1) - 1 == 0)
                pControl->DeleteThis();
        }
    }
};
struct Weak_1412BA5F0
{
    Listener_1412BA5F0* p;                  // 0x00
    Control_1412BA5F0* pControl;            // 0x08

    __forceinline Strong_1412BA5F0 Lock() const
    {
        Strong_1412BA5F0 t;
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
struct Sender_1412BA5F0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void OnExpired();
    char unk0x08[0x20];
    Weak_1412BA5F0 tListener;               // 0x28

    void Send(const Buffer_1412BA5F0* pBuffer, Message_1412BA5F0 tMessage);
};

// 0x00000001412BA5F0
void Sender_1412BA5F0::Send(const Buffer_1412BA5F0* pBuffer, Message_1412BA5F0 tMessage)
{
    const Strong_1412BA5F0 t = tListener.Lock();
    if (t.p)
    {
        const unsigned long long nSize = pBuffer->nSize;
        if (nSize == 0)
            return;
        typedef void (*OnMessage_t)(Listener_1412BA5F0*, Message_1412BA5F0, void*, unsigned long long);
        void* const pData = pBuffer->pData;
        const OnMessage_t pfnOnMessage = (*(OnMessage_t**)t.p)[1];
        pfnOnMessage(t.p, tMessage, pData, nSize);
        return;
    }
    OnExpired();
}
