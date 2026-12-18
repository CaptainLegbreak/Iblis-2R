// The out-of-line operator-> of a blz::unique_ptr (mem_unique_ptr.h line 219 asserts the pointer).
#include "D2Assert.h"

struct sub_0000000141B70F00_Object;

struct sub_0000000141B70F00_UniquePtr
{
    sub_0000000141B70F00_Object* pObject;                   // +0x00

    sub_0000000141B70F00_Object* operator->() const;
};

// 0x0000000141B70F00
sub_0000000141B70F00_Object* sub_0000000141B70F00_UniquePtr::operator->() const
{
#line 219 "package_cache\\blz\\3.11.4\\include\\blz\\mem_unique_ptr.h"
    D2_ASSERT(pObject != nullptr);
    return pObject;
}
