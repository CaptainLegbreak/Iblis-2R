extern void sub_0000000140D3B6D0(void*, void*, void*, bool); // 0x0000000140D3B6D0
// 0x0000000140D3BC70
void sub_0000000140D3BC70(void* p, void* a)
{
    sub_0000000140D3B6D0(p ? reinterpret_cast<void*>(reinterpret_cast<char*>(p) - 0x38) : nullptr, a, nullptr, true);
}
