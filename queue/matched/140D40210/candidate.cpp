extern void sub_0000000140D3F470(void*, void*, void*); // 0x0000000140D3F470
// 0x0000000140D40210
void sub_0000000140D40210(void* p, void* a, void* b)
{
    sub_0000000140D3F470(p ? reinterpret_cast<void*>(reinterpret_cast<char*>(p) - 0x38) : nullptr, a, b);
}
