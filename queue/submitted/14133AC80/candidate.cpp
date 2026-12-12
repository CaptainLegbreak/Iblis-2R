// A shared reference moved into a by-value argument: the source is left empty.
struct SharedRef_14133AC80
{
    void* pObject;                          // 0x00
    void* pControl;                         // 0x08

    SharedRef_14133AC80(SharedRef_14133AC80&& other) : pObject(other.pObject), pControl(other.pControl)
    {
        other.pObject = nullptr;
        other.pControl = nullptr;
    }
    ~SharedRef_14133AC80();
};

typedef void (*Handler_14133AC80)(void* pFirst, void* pSecond, SharedRef_14133AC80 ref);

// The callable that wraps a plain function pointer.
struct FunctionCallable_14133AC80
{
    virtual void Invoke(void*&& pFirst, void*&& pSecond, SharedRef_14133AC80&& ref);

    Handler_14133AC80 pfnHandler;           // 0x08
};

// 0x000000014133AC80
void FunctionCallable_14133AC80::Invoke(void*&& pFirst, void*&& pSecond, SharedRef_14133AC80&& ref)
{
    Handler_14133AC80 pfn = pfnHandler;
    pfn(pFirst, pSecond, static_cast<SharedRef_14133AC80&&>(ref));
}
