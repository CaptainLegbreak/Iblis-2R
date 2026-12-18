// Exit-time destructor of a global owning pointer (stands for the compiler's ??__F symbol): destroys the object
// 0x143542F18 holds (0x140F12260) and frees its 0x3C0 bytes.

extern void* g_0000000143542F18;   // 0x0000000143542F18
void sub_0000000140F12260(void* pObject);   // 0x0000000140F12260
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x0000000141C8DDF0
void sub_0000000141C8DDF0()
{
    void* pObject = g_0000000143542F18;
    if (pObject)
    {
        sub_0000000140F12260(pObject);
        operator delete(pObject, 0x3C0);
    }
}
