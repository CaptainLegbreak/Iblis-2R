extern void* sub_0000000140BD1BC0(unsigned long long); // 0x0000000140BD1BC0
extern void* sub_00000001415476A8(void*, bool); // 0x00000001415476A8
// 0x00000001415479FC
void* sub_00000001415479FC(bool flag)
{
    void* p = sub_0000000140BD1BC0(0x38);
    if (p != nullptr) { sub_00000001415476A8(p, flag); }
    return p;
}
