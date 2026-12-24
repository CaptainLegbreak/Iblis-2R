extern void sub_0000000140D58E90(void*, void*); // 0x0000000140D58E90
// 0x0000000140D59A60
void sub_0000000140D59A60(void* p, void* a)
{
    sub_0000000140D58E90(p ? reinterpret_cast<void*>(reinterpret_cast<char*>(p) - 0x38) : nullptr, a);
}
