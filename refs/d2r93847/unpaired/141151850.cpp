// The member at +0x130 of the object the global blz::unique_ptr 0x1435584D8 owns (its operator-> asserts the
// pointer).
#include "D2Assert.h"

struct sub_0000000141151850_Object
{
    char _unk0x000[0x130];
    char tMember130;                                 // +0x130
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

extern UniquePtr<sub_0000000141151850_Object> g_00000001435584D8;   // 0x00000001435584D8

// 0x0000000141151850
char* sub_0000000141151850()
{
    return &g_00000001435584D8->tMember130;
}
