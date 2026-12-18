// Allocation that throws on failure (operator new style): 0x1412F38B0 allocates; on null, an exception object
// built by 0x141218070 is thrown with the throw info 0x142286330. Written from the disassembly; the throw is the
// runtime call the compiler makes for `throw`.

struct sub_0000000141BBB830_Exception
{
    void* aFields[2];                                // +0x00
};

void* sub_00000001412F38B0(unsigned long long nSize);   // 0x00000001412F38B0
void sub_0000000141218070(sub_0000000141BBB830_Exception* pException);   // 0x0000000141218070
extern unsigned char g_0000000142286330[];   // 0x0000000142286330

// 0x0000000141BBB830
void* sub_0000000141BBB830(unsigned long long nSize)
{
    void* pMemory = sub_00000001412F38B0(nSize);
    if (pMemory)
        return pMemory;
    sub_0000000141BBB830_Exception tException;
    sub_0000000141218070(&tException);
    _CxxThrowException(&tException, reinterpret_cast<_ThrowInfo*>(g_0000000142286330));
}
