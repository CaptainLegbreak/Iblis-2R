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
extern const char g_00000001416799E8[];   // 0x00000001416799E8
void sub_00000001409AF1A0(void* p0);   // 0x00000001409AF1A0
struct Object_1409AD7D0;
void sub_00000001409AD7D0(Object_1409AD7D0* pThis);   // 0x00000001409AD7D0
struct Pool_1409ADE10;
void sub_00000001409ADE10(Pool_1409ADE10* pThis);   // 0x00000001409ADE10
struct Resources_1409EC000
{
    void sub_00000001409EC000();   // 0x00000001409EC000
};
extern const char g_0000000141645A60[];   // 0x0000000141645A60

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x00000001409AEC00
void* sub_00000001409AEC00(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001416799E8;
    sub_00000001409AF1A0(pObject);
    sub_00000001409AD7D0((Object_1409AD7D0*)(reinterpret_cast<char*>(pObject) + 0xB68));
    sub_00000001409ADE10((Pool_1409ADE10*)(reinterpret_cast<char*>(pObject) + 0x9D8));
    sub_00000001409ADE10((Pool_1409ADE10*)(reinterpret_cast<char*>(pObject) + 0x8D8));
    sub_00000001409ADE10((Pool_1409ADE10*)(reinterpret_cast<char*>(pObject) + 0x7D8));
    sub_00000001409ADE10((Pool_1409ADE10*)(reinterpret_cast<char*>(pObject) + 0x6D8));
    sub_00000001409ADE10((Pool_1409ADE10*)(reinterpret_cast<char*>(pObject) + 0x5D8));
    sub_00000001409ADE10((Pool_1409ADE10*)(reinterpret_cast<char*>(pObject) + 0x4D8));
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<char*>(pObject) + 0x478));
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<char*>(pObject) + 0x418));
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<char*>(pObject) + 0x3F0));
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<char*>(pObject) + 0x2F0));
    ((Resources_1409EC000*)(reinterpret_cast<char*>(pObject) + 0x48))->sub_00000001409EC000();
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141645A60;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
