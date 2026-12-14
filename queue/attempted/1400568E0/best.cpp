// The dynamic initializer of a two-element global array of 12-byte values: each element is constructed, then set
// from a zero value made before the loop, and the array's destructor is registered with atexit.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" int __cdecl atexit(void (__cdecl* pfnExit)());

#pragma pack(push, 4)
struct Value_00000001400568E0
{
    double d; float f;
};
#pragma pack(pop)

void* sub_00000001403264A0(void* pObject);   // 0x00000001403264A0
void __cdecl sub_00000001415D8180();   // 0x00000001415D8180

extern Value_00000001400568E0 g_0000000142621B70[2];   // 0x0000000142621B70
// iblis: differs this initializer sees two 12-byte values where 0x140F4A680 reads one 24-byte vector

// 0x00000001400568E0
int sub_00000001400568E0()
{
    Value_00000001400568E0 tZero;
    memset(&tZero, 0, sizeof(tZero));
    Value_00000001400568E0* pValue = g_0000000142621B70;
    for (unsigned long long nCount = 2; nCount != 0; --nCount)
    {
        sub_00000001403264A0(pValue);
        ++pValue;
    }
    g_0000000142621B70[0] = tZero;
    g_0000000142621B70[1] = tZero;
    return atexit(sub_00000001415D8180);
}
