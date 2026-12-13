// Hands a pointer to a virtual member function (its vcall thunk at 0x140519EB4) to the dispatcher with the argument by address.
void sub_0000000140519EB4();   // 0x0000000140519EB4
void sub_00000001413344F0(void* p, void (*pfn)(), void* c, void** pArg);   // 0x00000001413344F0

// 0x0000000141332E20
void sub_0000000141332E20(void* p, void* arg, void* c)
{
    sub_00000001413344F0(p, sub_0000000140519EB4, c, &arg);
}
