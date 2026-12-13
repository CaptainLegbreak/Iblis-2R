typedef void* (*Callback_1406CE750)(void* p1, int n2, void* p3, void* p4, void* p5, void* p6);

struct Invoker_1406CE750
{
    void* pVTable;
    Callback_1406CE750 pfnCallback;        // 0x08
};

// Calls the stored function pointer with the dereferenced arguments.
// 0x00000001406CE750
void* sub_00000001406CE750(Invoker_1406CE750* pThis, void** p1, int* p2, void** p3, void** p4, void** p5, void** p6)
{
    return pThis->pfnCallback(*p1, *p2, *p3, *p4, *p5, *p6);
}
