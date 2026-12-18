// Calls the virtual at vtable +0x18 of the object owned by the blz::unique_ptr at +0x8 (its operator-> asserts the
// pointer). Written from the disassembly.
#include "D2Assert.h"

class sub_0000000141A6ADD0_Interface
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();                          // vtable +0x18
};

template <typename T>
struct UniquePtr
{
    T* pObject;

    T* operator->() const
    {
#line 226 "package_cache\\blz\\3.11.4\\include\\blz\\mem_unique_ptr.h"
        D2_ASSERT(pObject != nullptr);
        return pObject;
    }
};

struct sub_0000000141A6ADD0_Object
{
    char _unk0x00[0x8];
    UniquePtr<sub_0000000141A6ADD0_Interface> tImpl;          // +0x8

    void Call();
};

// 0x0000000141A6ADD0
void sub_0000000141A6ADD0_Object::Call()
{
    tImpl->Slot18();
}
