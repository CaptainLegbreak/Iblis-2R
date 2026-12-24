extern void* sub_0000000140B56FD0(unsigned long long); // 0x0000000140B56FD0
extern void* sub_00000001414B9068(void*, bool); // 0x00000001414B9068
// 0x00000001414B93BC
void* sub_00000001414B93BC(bool flag)
{
    void* p = sub_0000000140B56FD0(0x38);
    if (p != nullptr) { sub_00000001414B9068(p, flag); }
    return p;
}
