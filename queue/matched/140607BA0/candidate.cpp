class Allocator_140607BA0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Panel_140603E40
{
    ~Panel_140603E40() noexcept;   // 0x0000000140603E40
};
struct Array_140609610;
struct sub_0000000140186690_Obj;
void sub_0000000140186690(sub_0000000140186690_Obj* pThis);   // 0x0000000140186690
void sub_0000000140609610(Array_140609610* pArray);   // 0x0000000140609610
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the sized delete takes the block and its size; the definition was generated from a body that forwards them

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_140607BA0
{
    char unk0x000[0x7A0];
    void* pData;                            // 0x7A0
    unsigned long long nSize;
    long long nCapacity;                    // 0x7B0  negative: storage not owned
};

// Scalar deleting destructor: frees the owned buffer at 0x7A0, runs the base destructor, then frees the 0x7B8-byte object when bit 0 of the flags is set (sized delete when bit 2 is also set).
// 0x0000000140607BA0
void* sub_0000000140607BA0(Object_140607BA0* pObject, unsigned int nFlags) noexcept
{
    if (pObject->nCapacity >= 0)
    {
        void* pMemory = pObject->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pObject->pData = nullptr;
    }
    sub_0000000140186690(reinterpret_cast<sub_0000000140186690_Obj*>(pObject->unk0x000 + 0x570));
    sub_0000000140609610(reinterpret_cast<Array_140609610*>(pObject->unk0x000 + 0x558));
    reinterpret_cast<Panel_140603E40*>(pObject)->~Panel_140603E40();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Allocator_140607BA0*>((char*)&g_0000000141998D18)->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x7B8);
    }
    return pObject;
}
