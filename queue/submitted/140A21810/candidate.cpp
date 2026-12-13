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
extern const char g_00000001417670C0[];   // 0x00000001417670C0
void sub_0000000140A21DB0(void* p0);   // 0x0000000140A21DB0
void sub_0000000140A203E0(void* p0);   // 0x0000000140A203E0
void sub_0000000140A20A20(void* p0);   // 0x0000000140A20A20
void sub_0000000140A5ED40(void* p0);   // 0x0000000140A5ED40
extern const char g_00000001417320E0[];   // 0x00000001417320E0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140A21810
void* sub_0000000140A21810(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001417670C0;
    sub_0000000140A21DB0(pObject);
    sub_0000000140A203E0(reinterpret_cast<char*>(pObject) + 0xB68);
    sub_0000000140A20A20(reinterpret_cast<char*>(pObject) + 0x9D8);
    sub_0000000140A20A20(reinterpret_cast<char*>(pObject) + 0x8D8);
    sub_0000000140A20A20(reinterpret_cast<char*>(pObject) + 0x7D8);
    sub_0000000140A20A20(reinterpret_cast<char*>(pObject) + 0x6D8);
    sub_0000000140A20A20(reinterpret_cast<char*>(pObject) + 0x5D8);
    sub_0000000140A20A20(reinterpret_cast<char*>(pObject) + 0x4D8);
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<char*>(pObject) + 0x478));
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<char*>(pObject) + 0x418));
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<char*>(pObject) + 0x3F0));
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<char*>(pObject) + 0x2F0));
    sub_0000000140A5ED40(reinterpret_cast<char*>(pObject) + 0x48);
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001417320E0;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
