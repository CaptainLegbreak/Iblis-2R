struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned int nAlign);
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

struct Obj_140284F60
{
    unsigned int dwMagic;                   // 0x00
    char unk0x04[0x24];
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    char unk0x38[0x10];
    int nId;                                // 0x48
    char unk0x4C[0x34];
};

// Allocates and zeroes a 0x80-byte object with magic 0x01020304 and id -1.
// 0x0000000140284F60
Obj_140284F60* sub_0000000140284F60()
{
    sub_00000001407D0100();
    Obj_140284F60* pObj = (Obj_140284F60*)reinterpret_cast<IAllocator*>((char*)&allocator)->Alloc(0x80, 0x10);
    *pObj = Obj_140284F60();
    pObj->p28 = nullptr;
    pObj->p30 = nullptr;
    pObj->dwMagic = 0x01020304;
    pObj->nId = -1;
    return pObj;
}
