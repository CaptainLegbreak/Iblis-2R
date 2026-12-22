extern void sub_0000000140DC3740(void*, void*, void*); // 0x0000000140DC3740
// 0x0000000140DC44E0
void sub_0000000140DC44E0(void* p, void* a, void* b)
{
    sub_0000000140DC3740(p ? reinterpret_cast<void*>(reinterpret_cast<char*>(p) - 0x38) : nullptr, a, b);
}
