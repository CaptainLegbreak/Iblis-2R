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

struct Object_140B1B110
{
    char pad000[0x128];
    void* p128;                              // 0x128
    char pad130[0x70];
};

void sub_00000001407C2850(Object_140B1B110* pObject);   // 0x00000001407C2850
void sub_0000000140B1AC50(void* pMember);   // 0x0000000140B1AC50
void sub_0000000140B1AD20(void* pMember);   // 0x0000000140B1AD20
void sub_0000000140B1ADE0(void* pMember);   // 0x0000000140B1ADE0
void sub_0000000140B1B0A0(void* pMember);   // 0x0000000140B1B0A0
void sub_0000000140B1B1B0(void* pOwner, void* pChild);   // 0x0000000140B1B1B0

// Destroys an object's members from last to first, then the base, and frees it.
// 0x0000000140B1B110
void sub_0000000140B1B110(void* pUnused, Object_140B1B110* pObject)
{
    if (!pObject)
        return;
    char* p = reinterpret_cast<char*>(pObject);
    sub_0000000140B1AC50(p + 0x1A0);
    sub_0000000140B1AD20(p + 0x180);
    sub_0000000140B1ADE0(p + 0x158);
    sub_0000000140B1B0A0(p + 0x130);
    if (pObject->p128)
        sub_0000000140B1B1B0(pUnused, pObject->p128);
    sub_00000001407C2850(pObject);
    GetAllocator()->Free(pObject);
}
