// Constructor: clears the pointers at +0x00 and +0x08, constructs the member at +0x10 (0x140A3F220) and clears the
// pointers at +0x40 and +0x48. Written from the disassembly.

struct sub_000000014004A8D0_Object;

struct sub_0000000140B14CD0_Object
{
    void* p00;                                       // +0x00
    void* p08;                                       // +0x08
    unsigned char aMember10[0x30];                   // +0x10
    void* p40;                                       // +0x40
    void* p48;                                       // +0x48
};

sub_000000014004A8D0_Object* sub_0000000140A3F220(sub_000000014004A8D0_Object* pObject);   // 0x0000000140A3F220

// 0x0000000140B14CD0
sub_0000000140B14CD0_Object* sub_0000000140B14CD0(sub_0000000140B14CD0_Object* pObject)
{
    pObject->p00 = nullptr;
    pObject->p08 = nullptr;
    sub_0000000140A3F220(reinterpret_cast<sub_000000014004A8D0_Object*>(pObject->aMember10));
    pObject->p40 = nullptr;
    pObject->p48 = nullptr;
    return pObject;
}
