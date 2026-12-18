// The out-of-line operator-> of a blz::unique_ptr (mem_unique_ptr.h line 226 asserts the pointer).
#include "D2Assert.h"

struct sub_000000014140FC90_Object;

struct sub_000000014140FC90_UniquePtr
{
    sub_000000014140FC90_Object* pObject;                   // +0x00

    sub_000000014140FC90_Object* operator->() const;
};

// 0x000000014140FC90
sub_000000014140FC90_Object* sub_000000014140FC90_UniquePtr::operator->() const
{
#line 226 "package_cache\\blz\\3.11.4\\include\\blz\\mem_unique_ptr.h"
    D2_ASSERT(pObject != nullptr);
    return pObject;
}
