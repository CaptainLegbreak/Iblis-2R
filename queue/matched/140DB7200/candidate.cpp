extern void sub_0000000140DB6FB0(void*, void*, void*); // 0x0000000140DB6FB0
// 0x0000000140DB7200
void sub_0000000140DB7200(void* p, void* a, void* b)
{
    sub_0000000140DB6FB0(p ? reinterpret_cast<void*>(reinterpret_cast<char*>(p) - 0x38) : nullptr, a, b);
}
