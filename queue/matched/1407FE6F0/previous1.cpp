struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

// The inlined operator new/delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct SmallArray_00000001407F08C0
{
    char aData[0x20];
};

struct Worker_1407FE6F0
{
    const void* pVtbl;               // 0x00
    char aUnk08[0x18];
    SmallArray_00000001407F08C0 tMember;      // 0x20
    void* hHandle;                   // 0x40
};

extern const char g_0000000141756770[];   // 0x0000000141756770
void sub_00000001407F08C0(SmallArray_00000001407F08C0* pMember);   // 0x00000001407F08C0

// Scalar deleting destructor: resets the vtable, closes the handle if one is open, destroys the member at 0x20,
// then frees the object through the global allocator when bit 0 of the flags is set.
// 0x00000001407FE6F0
Worker_1407FE6F0* sub_00000001407FE6F0(Worker_1407FE6F0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141756770;
    if (pThis->hHandle)
        CloseHandle(pThis->hHandle);
    sub_00000001407F08C0(&pThis->tMember);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
