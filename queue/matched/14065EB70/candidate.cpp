typedef void* (*Callback_14065EB70)(void* p1, int n2, void* p3, void* p4, void* p5, void* p6);

struct Invoker_14065EB70
{
    void* pVTable;
    Callback_14065EB70 pfnCallback;        // 0x08
};

// Calls the stored function pointer with the dereferenced arguments.
// 0x000000014065EB70
void* sub_000000014065EB70(Invoker_14065EB70* pThis, void** p1, int* p2, void** p3, void** p4, void** p5, void** p6)
{
    return pThis->pfnCallback(*p1, *p2, *p3, *p4, *p5, *p6);
}
