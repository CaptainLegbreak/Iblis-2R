extern void sub_0000000140D3A690(void*, void*); // 0x0000000140D3A690
// 0x0000000140D3AF00
void sub_0000000140D3AF00(void* p, void* a)
{
    sub_0000000140D3A690(p ? reinterpret_cast<void*>(reinterpret_cast<char*>(p) - 0x38) : nullptr, a);
}
