// Invokes the handler behind the tagged pointer at +8 (virtual slot 1) with the stored value and the flag as rvalue
// references (a std::function-style invoker; MSVC materializes the temporaries right to left), then, unless the flag
// is set, hands the value to the owner's slot 4.
struct Handler1413925E0
{
    virtual void Slot0();
    virtual void Invoke(void*&& pValue, bool&& bFlag);
};

struct Holder1413925E0
{
    unsigned long long nTagged;   // bit 0 set: the rest is the handler's address
};

struct Owner1413925E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Release(void* pValue);
};

struct Object1413925E0
{
    void* pVtbl;                  // 0x00
    Holder1413925E0 tHandler;     // 0x08
    char aUnk10[0x20];            // 0x10
    void* pValue;                 // 0x30
    Owner1413925E0* pOwner;       // 0x38
};

template <class T>
inline T Copy1413925E0(T value)
{
    return value;
}

inline void Call1413925E0(Holder1413925E0* pHolder, void*&& pValue, bool&& bFlag)
{
    Handler1413925E0* pHandler = (Handler1413925E0*)pHolder;
    if (*(const unsigned char*)pHolder & 1)
        pHandler = (Handler1413925E0*)(pHolder->nTagged & ~1ull);
    pHandler->Invoke(static_cast<void*&&>(pValue), static_cast<bool&&>(bFlag));
}

// 0x00000001413925E0
void sub_00000001413925E0(Object1413925E0* pObject, const bool& bFlag)
{
    bool bKeep = bFlag;
    Call1413925E0(&pObject->tHandler, Copy1413925E0(pObject->pValue), Copy1413925E0(bKeep));
    if (!bKeep)
        pObject->pOwner->Release(pObject->pValue);
}
