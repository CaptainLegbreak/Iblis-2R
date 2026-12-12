// Invokes a bound call: the stored function with the given first argument and the five stored arguments (a tuple keeps
// its elements in reverse order, so the first stored argument is the last member).
typedef void (*sub_0000000140415D10_Fn)(void* p1, void* p2, void* p3, void* p4, void* p5, void* p6);

struct sub_0000000140415D10_Binder
{
    void* pUnk0x00;                         // 0x00
    sub_0000000140415D10_Fn pfnCall;        // 0x08
    void* pArg6;                            // 0x10
    void* pArg5;                            // 0x18
    void* pArg4;                            // 0x20
    void* pArg3;                            // 0x28
    void* pArg2;                            // 0x30
};

// 0x0000000140415D10
void sub_0000000140415D10(sub_0000000140415D10_Binder* pBinder, void** ppArg)
{
    pBinder->pfnCall(*ppArg, pBinder->pArg2, pBinder->pArg3, pBinder->pArg4, pBinder->pArg5, pBinder->pArg6);
}
