extern void sub_0000000140D45E20(void*, void*, void*, void*); // 0x0000000140D45E20
// 0x0000000140D467D0
void sub_0000000140D467D0(void* p, void* a, void* b, void* c)
{
    sub_0000000140D45E20(p ? reinterpret_cast<void*>(reinterpret_cast<char*>(p) - 0x38) : nullptr, a, b, c);
}
