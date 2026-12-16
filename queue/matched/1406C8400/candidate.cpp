class Heap_1406C8400
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern void* g_0000000141746B18[];   // 0x0000000141746B18

void* sub_0000000140666EE0(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140666EE0


// Allocates the object from the heap, runs the base constructor with the two arguments,
// clears the pointer at +0x88 and installs the derived vtable.
// 0x00000001406C8400
void* sub_00000001406C8400(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_1406C8400*)g_0000000141A87F18)->Alloc(0x90, 4);
    if (pMemory)
    {
        sub_0000000140666EE0(pMemory, pFirst, pSecond);
        *(void**)((char*)pMemory + 0x88) = 0;
        *(void***)pMemory = g_0000000141746B18;
        return pMemory;
    }
    return 0;
}
