extern void sub_0000000140DCA0F0(void*, void*, void*, void*); // 0x0000000140DCA0F0
// 0x0000000140DCAAA0
void sub_0000000140DCAAA0(void* p, void* a, void* b, void* c)
{
    sub_0000000140DCA0F0(p ? reinterpret_cast<void*>(reinterpret_cast<char*>(p) - 0x38) : nullptr, a, b, c);
}
