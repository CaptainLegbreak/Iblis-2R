struct sub_000000014063F990_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_0000000141650438[];   // 0x0000000141650438

struct Object_1405E8120;
Object_1405E8120* sub_00000001405E8120(Object_1405E8120* pThis, void* pArg1, void* pArg2);   // 0x00000001405E8120

// The 0x200-byte base object (built by 0x1405E8120) extended with its own vtable and two settings.
struct Derived_1405E8DB0
{
    const void* pVtbl;                          // 0x000
    char unk0x008[0x200 - 0x8];
    int n200;                                   // 0x200
    int n204;                                   // 0x204
};

// 0x00000001405E8DB0
Derived_1405E8DB0* sub_00000001405E8DB0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_000000014063F990_Heap*>((char*)&g_0000000141998D18)->Alloc(sizeof(Derived_1405E8DB0), 4);
    if (pMemory)
    {
        Derived_1405E8DB0* pObject = (Derived_1405E8DB0*)pMemory;
        sub_00000001405E8120((Object_1405E8120*)pObject, pFirst, pSecond);
        pObject->n200 = 3;
        pObject->pVtbl = g_0000000141650438;
        pObject->n204 = 5;
        return pObject;
    }
    return nullptr;
}
