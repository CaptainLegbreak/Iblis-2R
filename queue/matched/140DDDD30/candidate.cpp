extern void sub_0000000140DDD160(void*, void*); // 0x0000000140DDD160
// 0x0000000140DDDD30
void sub_0000000140DDDD30(void* p, void* a)
{
    sub_0000000140DDD160(p ? reinterpret_cast<void*>(reinterpret_cast<char*>(p) - 0x38) : nullptr, a);
}
