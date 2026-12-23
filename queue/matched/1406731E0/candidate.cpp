class Allocator_1406731E0
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Panel_1406732B0;
Panel_1406732B0* sub_00000001406732B0(Panel_1406732B0* pThis, const char* szName, void* pOwner);   // 0x00000001406732B0

// Allocates a 0x558-byte object (4-byte aligned) and constructs it.
// 0x00000001406731E0
void* sub_00000001406731E0(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_1406731E0*>((char*)&g_0000000141A87F18)->Alloc(0x558, 4);
    if (pMemory)
        return ((void*)sub_00000001406732B0((Panel_1406732B0*)pMemory, (const char*)pArg1, pArg2));
    return nullptr;
}
