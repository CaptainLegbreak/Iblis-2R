struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);   // 0x00000001415DCA58
void sub_0000000140900760(void* pObject);   // 0x0000000140900760

// Scalar deleting destructor (compiler-made in the original): destroys the member at +0x38 and the critical section
// at +0x08, then frees the object when asked to. The object stays a plain pointer so the null check before the free
// survives, as in the original.
// 0x00000001414DFC10
void* sub_00000001414DFC10(void* pObject, unsigned int nFlags)
{
    sub_0000000140900760(static_cast<char*>(pObject) + 0x38);
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(static_cast<char*>(pObject) + 0x08));
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
