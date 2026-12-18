// Exit-time destructor of a global owning pointer (stands for the compiler's ??__F symbol): destroys the object
// 0x143BF6C48 holds (0x1417F98E0) and frees its 0x80 bytes.

extern void* g_0000000143BF6C48;   // 0x0000000143BF6C48
void sub_00000001417F98E0(void* pObject);   // 0x00000001417F98E0
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x0000000141CACB80
void sub_0000000141CACB80()
{
    void* pObject = g_0000000143BF6C48;
    if (pObject)
    {
        sub_00000001417F98E0(pObject);
        operator delete(pObject, 0x80);
    }
}
