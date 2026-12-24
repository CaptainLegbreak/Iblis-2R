extern void sub_0000000140D29F30(void*, void*, void*, void*); // 0x0000000140D29F30
// 0x0000000140D2A9E0
void sub_0000000140D2A9E0(void* p, void* a, void* b, void* c)
{
    sub_0000000140D29F30(p ? reinterpret_cast<void*>(reinterpret_cast<char*>(p) - 0x38) : nullptr, a, b, c);
}
