extern void sub_0000000140D31AD0(void*, void*); // 0x0000000140D31AD0
// 0x0000000140D31E70
void sub_0000000140D31E70(void* p, void* a)
{
    sub_0000000140D31AD0(p ? reinterpret_cast<void*>(reinterpret_cast<char*>(p) - 0x38) : nullptr, a);
}
