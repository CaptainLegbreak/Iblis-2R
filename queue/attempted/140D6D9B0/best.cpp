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
extern const char g_00000001417A4830[];   // 0x00000001417A4830
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}
struct Object_140D6D9B0
{
    const void* pVtbl;   // 0x00
    void* apData[5];   // 0x08
};
// 0x0000000140D6D9B0
Object_140D6D9B0* sub_0000000140D6D9B0()
{
    Object_140D6D9B0* pObject = (Object_140D6D9B0*)GetAllocator()->Alloc(0x30, 16);
    if (pObject)
    {
        pObject->pVtbl = g_00000001417A4830;
        pObject->apData[0] = 0;
        pObject->apData[1] = 0;
        pObject->apData[2] = 0;
        pObject->apData[3] = 0;
        pObject->apData[4] = 0;
        return pObject;
    }
    return 0;
}
