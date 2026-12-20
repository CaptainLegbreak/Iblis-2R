extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Payload_140CBBA50
{
    void* p00;                                  // 0x00
    unsigned long long nOwnerId;                // 0x08
    int nValue;                                 // 0x10
};

struct SharedPayload_140CBBA50
{
    ~SharedPayload_140CBBA50()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    Payload_140CBBA50* pObject;                 // 0x00
    RefCount_0000000140847080* pRefCount;       // 0x08
};

class Widget_140CBBA50
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual unsigned long long GetId();         // slot 11 (+0x58)

    char unk0x008[0x16C - 0x08];
    int nValue;                                 // 0x16C
};

// Takes the value from a shared payload addressed to this widget (matching its id); the payload is passed by value.
// 0x0000000140CBBA50
void sub_0000000140CBBA50(Widget_140CBBA50* pWidget, SharedPayload_140CBBA50 tPayload)
{
    if (pWidget)
    {
        Payload_140CBBA50* pObject = tPayload.pObject;
        if (pObject && pWidget->GetId() == pObject->nOwnerId)
            pWidget->nValue = pObject->nValue;
    }
}
