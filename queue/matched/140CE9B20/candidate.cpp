void* sub_00000001400A55E0(void* p); // 0x00000001400A55E0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int sub_0000000140823E40(void* p); // 0x0000000140823E40
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140CE9B20
bool sub_0000000140CE9B20(void* p)
{
    return sub_0000000140823E40(sub_00000001400A55E0(p)) == 0;
}
