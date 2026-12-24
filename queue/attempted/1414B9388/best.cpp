extern void* sub_0000000140B56FD0(unsigned long long); // 0x0000000140B56FD0
extern void* sub_00000001414B8FEC(void*, void*); // 0x00000001414B8FEC
// 0x00000001414B9388
void* sub_00000001414B9388(void* src)
{
    void* p = sub_0000000140B56FD0(0x38);
    return p ? sub_00000001414B8FEC(p, src) : nullptr;
}
