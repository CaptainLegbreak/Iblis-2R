// The out-of-line operator-> of a blz::unique_ptr (mem_unique_ptr.h line 226 asserts the pointer).
#include "D2Assert.h"

struct sub_0000000141B70EC0_Object;

struct sub_0000000141B70EC0_UniquePtr
{
    sub_0000000141B70EC0_Object* pObject;                   // +0x00

    sub_0000000141B70EC0_Object* operator->() const;
};

// 0x0000000141B70EC0
sub_0000000141B70EC0_Object* sub_0000000141B70EC0_UniquePtr::operator->() const
{
#line 226 "package_cache\\blz\\3.11.4\\include\\blz\\mem_unique_ptr.h"
    D2_ASSERT(pObject != nullptr);
    return pObject;
}
