extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_0000000141756BF0[];   // 0x0000000141756BF0
extern const char g_0000000141756C08[];   // 0x0000000141756C08

struct Object_140803DD0
{
    const void* pVtbl;          // 0x00
    char pad08[0x10 - 0x08];
    const void* pVtbl2;         // 0x10
    char pad18[0x38 - 0x18];
    void* hHandle;              // 0x38
};

void sub_0000000140801DB0(void* pObject);   // 0x0000000140801DB0

// Scalar deleting destructor.
// 0x0000000140803DD0
Object_140803DD0* sub_0000000140803DD0(Object_140803DD0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141756BF0;
    pThis->pVtbl2 = g_0000000141756C08;
    if (pThis->hHandle != (void*)-1)
    {
        CloseHandle(pThis->hHandle);
        pThis->hHandle = (void*)-1;
    }
    sub_0000000140801DB0(pThis);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
