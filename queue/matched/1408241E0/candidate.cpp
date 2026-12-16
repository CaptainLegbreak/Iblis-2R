// Runs the stored predicate; when it passes, calls one of two stored handlers: with a pointer to the payload at +0x10
// when the flag at +8 is set, otherwise with the id at +0xC.
struct Payload_1408241E0;

struct IPredicate_1408241E0
{
    virtual void Slot0();
    virtual bool Invoke();
};
struct IPayloadHandler_1408241E0
{
    virtual void Slot0();
    virtual void Invoke(Payload_1408241E0** ppPayload);
};
struct IIdHandler_1408241E0
{
    virtual void Slot0();
    virtual void Invoke(int* pId);
};

template <class T>
struct TaggedSlot_1408241E0
{
    unsigned long long nValue;

    // Bit 0 set: the slot holds a heap pointer; clear: the object lives in the slot itself.
    T* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (T*)(nValue & ~1ull) : (T*)this;
    }
};

struct Object_1408241E0
{
    char pad00[0x08];
    bool bPayload;                          // 0x08
    char pad09[0x0C - 0x09];
    int nId;                                // 0x0C
    char aPayload[0x78 - 0x10];             // 0x10
    TaggedSlot_1408241E0<IIdHandler_1408241E0> tIdHandler;          // 0x78
    char pad80[0xA0 - 0x80];
    TaggedSlot_1408241E0<IPayloadHandler_1408241E0> tPayloadHandler;   // 0xA0
    char padA8[0x140 - 0xA8];
    TaggedSlot_1408241E0<IPredicate_1408241E0> tPredicate;          // 0x140
};

// 0x00000001408241E0
void sub_00000001408241E0(Object_1408241E0* pThis)
{
    if (!pThis->tPredicate.Get()->Invoke())
        return;
    if (pThis->bPayload)
    {
        Payload_1408241E0* pPayload = (Payload_1408241E0*)pThis->aPayload;
        pThis->tPayloadHandler.Get()->Invoke(&pPayload);
    }
    else
    {
        int nId = pThis->nId;
        pThis->tIdHandler.Get()->Invoke(&nId);
    }
}
