extern void* sub_0000000140BD1BC0(unsigned long long); // 0x0000000140BD1BC0
extern void* sub_000000014154762C(void*, void*); // 0x000000014154762C
// 0x00000001415479C8
void* sub_00000001415479C8(void* src)
{
    void* p = sub_0000000140BD1BC0(0x38);
    return p ? sub_000000014154762C(p, src) : nullptr;
}
