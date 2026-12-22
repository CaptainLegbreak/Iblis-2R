extern void sub_0000000140DBF9A0(void*, void*, void*, bool); // 0x0000000140DBF9A0
// 0x0000000140DBFF40
void sub_0000000140DBFF40(void* p, void* a)
{
    sub_0000000140DBF9A0(p ? reinterpret_cast<void*>(reinterpret_cast<char*>(p) - 0x38) : nullptr, a, nullptr, true);
}
