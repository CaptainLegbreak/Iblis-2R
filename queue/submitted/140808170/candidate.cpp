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

extern const char g_0000000141756EC8[];   // 0x0000000141756EC8
extern const char g_0000000141756770[];   // 0x0000000141756770

struct Base_1407FFE20
{
    const void* pVtbl;   // 0x00
};

struct Buffers_1407FFE20 : Base_1407FFE20
{
    void* pFirst;    // 0x08
    void* p10;       // 0x10
    void* pSecond;   // 0x18
    // 0x00000001407FFE20
    ~Buffers_1407FFE20();
};

struct Object_140808170
{
    const void* pVtbl;          // 0x00
    char pad08[0x20 - 0x08];
    char tMember20[0x20];       // 0x20
    void* hHandle;              // 0x40
    char pad48[0x60 - 0x48];
    Buffers_1407FFE20 tBuffers;  // 0x60
};

struct SmallArray_00000001407F08C0;
void sub_00000001407F08C0(SmallArray_00000001407F08C0* pArray);   // 0x00000001407F08C0

// Scalar deleting destructor.
// 0x0000000140808170
Object_140808170* sub_0000000140808170(Object_140808170* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141756EC8;
    pThis->tBuffers.~Buffers_1407FFE20();
    pThis->pVtbl = g_0000000141756770;
    if (pThis->hHandle)
        CloseHandle(pThis->hHandle);
    sub_00000001407F08C0(reinterpret_cast<SmallArray_00000001407F08C0*>(pThis->tMember20));
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
