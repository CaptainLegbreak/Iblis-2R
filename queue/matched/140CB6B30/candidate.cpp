// 0x0000000140CB6B30  allocates the 0x9D8-byte object from the game heap and builds it on the base constructor

class Heap_140CB6B30
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern void* g_0000000141794CF8[];   // 0x0000000141794CF8

void* sub_000000014066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350
// iblis: differs this caller still passes its two arguments in rdx and r8; the base constructor itself takes only this

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Object_140CB6B30
{
    void** pVtbl;                           // 0x000
    char unk0x008[0x168 - 0x008];
    int nIndex;                             // 0x168
    char aData[0x9D8 - 0x16C];              // 0x16C
};

// 0x0000000140CB6B30
void* sub_0000000140CB6B30(void* pOwner, void* pFirst, void* pSecond)
{
    Object_140CB6B30* pObject = (Object_140CB6B30*)((Heap_140CB6B30*)g_0000000141A87F18)->Alloc(0x9D8, 4);
    if (pObject)
    {
        sub_000000014066E350(pObject, pFirst, pSecond);
        pObject->pVtbl = g_0000000141794CF8;
        pObject->nIndex = -1;
        memset(pObject->aData, 0, sizeof(pObject->aData));
        return pObject;
    }
    return 0;
}
