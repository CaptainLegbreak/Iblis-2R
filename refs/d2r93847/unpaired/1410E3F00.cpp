
// A deleter: destroys the object (0x1410D03B0) and gives its memory back through the allocator at +0x10 (its virtual at
// +0x20); nothing for a null pointer. Written from the disassembly.

class sub_00000001410E3F00_Allocator
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);              // vtable +0x20
};

struct sub_00000001410E3F00_Object;

void sub_00000001410D03B0(void* pObject);   // 0x00000001410D03B0

struct sub_00000001410E3F00_Deleter
{
    char _unk0x00[0x10];
    sub_00000001410E3F00_Allocator* pAllocator;             // +0x10

    void operator()(sub_00000001410E3F00_Object* pObject) const;
};

// 0x00000001410E3F00
void sub_00000001410E3F00_Deleter::operator()(sub_00000001410E3F00_Object* pObject) const
{
    if (pObject)
    {
        sub_00000001410E3F00_Allocator* pFrom = pAllocator;
        sub_00000001410D03B0(pObject);
        pFrom->Free(pObject);
    }
}
