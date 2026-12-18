// Exit-time destructor of a global owning pointer (stands for the compiler's ??__F symbol): destroys the object
// 0x1434F6480 holds (0x140E000A0) and frees its 0x1408A0 bytes.

extern void* g_00000001434F6480;   // 0x00000001434F6480
void sub_0000000140E000A0(void* pObject);   // 0x0000000140E000A0
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x0000000141C8C9F0
void sub_0000000141C8C9F0()
{
    void* pObject = g_00000001434F6480;
    if (pObject)
    {
        sub_0000000140E000A0(pObject);
        operator delete(pObject, 0x1408A0);
    }
}
