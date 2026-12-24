// A shared reference moved into a by-value argument: the source is left empty.
struct SharedRef_1412B41D0
{
    void* pObject;                          // 0x00
    void* pControl;                         // 0x08

    SharedRef_1412B41D0(SharedRef_1412B41D0&& other) : pObject(other.pObject), pControl(other.pControl)
    {
        other.pObject = nullptr;
        other.pControl = nullptr;
    }
    ~SharedRef_1412B41D0();
};

typedef void (*Handler_1412B41D0)(void* pFirst, void* pSecond, SharedRef_1412B41D0 ref);

// The callable that wraps a plain function pointer.
struct FunctionCallable_1412B41D0
{
    virtual void Invoke(void*&& pFirst, void*&& pSecond, SharedRef_1412B41D0&& ref);

    Handler_1412B41D0 pfnHandler;           // 0x08
};

// 0x00000001412B41D0
void FunctionCallable_1412B41D0::Invoke(void*&& pFirst, void*&& pSecond, SharedRef_1412B41D0&& ref)
{
    Handler_1412B41D0 pfn = pfnHandler;
    pfn(pFirst, pSecond, static_cast<SharedRef_1412B41D0&&>(ref));
}
