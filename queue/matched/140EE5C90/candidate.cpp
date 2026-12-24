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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);   // 0x000000014154EA40
extern void* g_00000001416C3860[];   // 0x00000001416C3860
struct Queue_140EE5E60;
void sub_0000000140EE5E60(Queue_140EE5E60* pThis);   // 0x0000000140EE5E60
void sub_0000000140777760(void* p0);   // 0x0000000140777760
extern void* g_00000001416872C0[];   // 0x00000001416872C0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140EE5C90
void* sub_0000000140EE5C90(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = (const char*)g_00000001416C3860;
    sub_0000000140EE5E60((Queue_140EE5E60*)pObject);
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<char*>(pObject) + 0x48));
    sub_0000000140777760(reinterpret_cast<char*>(pObject) + 0x38);
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = (const char*)g_00000001416872C0;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
