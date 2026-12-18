// Exit-time destructor of a global owning pointer (stands for the compiler's ??__F symbol): destroys the object
// 0x142A886E8 holds (0x1408583F0) and frees its 0x10 bytes.

extern void* g_0000000142A886E8;   // 0x0000000142A886E8
void sub_00000001408583F0(void* pObject);   // 0x00000001408583F0
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x0000000141C7E2E0
void sub_0000000141C7E2E0()
{
    void* pObject = g_0000000142A886E8;
    if (pObject)
    {
        sub_00000001408583F0(pObject);
        operator delete(pObject, 0x10);
    }
}
