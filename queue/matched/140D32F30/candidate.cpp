extern void sub_0000000140D32CE0(void*, void*, void*); // 0x0000000140D32CE0
// 0x0000000140D32F30
void sub_0000000140D32F30(void* p, void* a, void* b)
{
    sub_0000000140D32CE0(p ? reinterpret_cast<void*>(reinterpret_cast<char*>(p) - 0x38) : nullptr, a, b);
}
