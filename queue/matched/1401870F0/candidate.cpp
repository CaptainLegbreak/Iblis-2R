class Heap_1401870F0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

void* sub_00000001401871C0(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001401871C0

// 0x00000001401870F0
void* sub_00000001401870F0(void* pOwner, void* pArg1, void* pArg2)
{
    void* pMemory = ((Heap_1401870F0*)((char*)&g_0000000141998D18))->Alloc(0xCA0, 4);
    if (pMemory)
        return sub_00000001401871C0(pMemory, pArg1, pArg2);
    return 0;
}
