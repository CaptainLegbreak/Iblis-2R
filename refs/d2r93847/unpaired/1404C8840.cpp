// PlrMsg.cpp: the out-of-line operator-> of a blz::unique_ptr (mem_unique_ptr.h line 226 asserts the pointer).
#include "D2Assert.h"

struct sub_00000001404C8840_Object;

struct sub_00000001404C8840_UniquePtr
{
    sub_00000001404C8840_Object* pObject;            // +0x00

    sub_00000001404C8840_Object* operator->() const;
};

// 0x00000001404C8840
sub_00000001404C8840_Object* sub_00000001404C8840_UniquePtr::operator->() const
{
#line 226 "package_cache\\blz\\3.11.4\\include\\blz\\mem_unique_ptr.h"
    D2_ASSERT(pObject != nullptr);
    return pObject;
}
