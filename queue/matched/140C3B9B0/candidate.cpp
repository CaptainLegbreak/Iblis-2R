// 0x0000000140C3B9B0  allocates the 0x9D8-byte object from the game heap and builds it on the base constructor

#include <cstring>

class Heap_140C3B9B0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416A7998[];   // 0x00000001416A7998

void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10
// iblis: differs this caller still passes its two arguments in rdx and r8; the base constructor itself takes only this


struct Object_140C3B9B0
{
    void** pVtbl;                           // 0x000
    char unk0x008[0x168 - 0x008];
    int nIndex;                             // 0x168
    char aData[0x9D8 - 0x16C];              // 0x16C
};

// 0x0000000140C3B9B0
void* sub_0000000140C3B9B0(void* pOwner, void* pFirst, void* pSecond)
{
    Object_140C3B9B0* pObject = (Object_140C3B9B0*)((Heap_140C3B9B0*)((char*)&g_0000000141998D18))->Alloc(0x9D8, 4);
    if (pObject)
    {
        Object_1405FEA10(pObject, pFirst, pSecond);
        pObject->pVtbl = g_00000001416A7998;
        pObject->nIndex = -1;
        memset(pObject->aData, 0, sizeof(pObject->aData));
        return pObject;
    }
    return 0;
}
