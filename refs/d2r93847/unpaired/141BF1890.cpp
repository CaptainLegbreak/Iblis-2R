// Calls the virtual at vtable +0x30 of every object in the pointer array at +0x08..+0x10. Written from the
// disassembly.

class sub_0000000141BF1890_Item
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();                           // vtable +0x30
};

struct sub_0000000141BF1890_Object
{
    void* p00;                                       // +0x00
    sub_0000000141BF1890_Item** ppBegin;             // +0x08
    sub_0000000141BF1890_Item** ppEnd;               // +0x10
};

// 0x0000000141BF1890
void sub_0000000141BF1890(sub_0000000141BF1890_Object* pObject)
{
    for (sub_0000000141BF1890_Item** ppItem = pObject->ppBegin, **ppEnd = pObject->ppEnd; ppItem != ppEnd; ++ppItem)
    {
        (*ppItem)->Slot30();
    }
}
