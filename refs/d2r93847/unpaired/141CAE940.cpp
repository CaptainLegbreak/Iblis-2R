// Exit-time destructor of a global owning pointer (stands for the compiler's ??__F symbol): destroys the object
// 0x143BFA408 holds (0x1418104C0) and frees its 0x10 bytes.

extern void* g_0000000143BFA408;   // 0x0000000143BFA408
void sub_00000001418104C0(void* pObject);   // 0x00000001418104C0
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x0000000141CAE940
void sub_0000000141CAE940()
{
    void* pObject = g_0000000143BFA408;
    if (pObject)
    {
        sub_00000001418104C0(pObject);
        operator delete(pObject, 0x10);
    }
}
