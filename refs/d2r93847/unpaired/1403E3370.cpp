// 0x00000001403E3370  D2Common\src\DataTbls\FieldTbls.cpp
// From Iblis-Codex's DATATBLS_FreeField (Source/D2Common/DATATBLS/FieldTbls.cpp). D2R frees through the global
// allocator object (0x1412063C0) instead of the 1.14d pool free; its vtable slot +0x20 frees a block.
#include "D2Assert.h"

struct D2FieldStrc;

struct D2AllocatorStrc
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Free(void* pMemory);
};

D2AllocatorStrc* FOG_GetAllocator();   // 0x00000001412063C0

// 0x00000001403E3370
void DATATBLS_FreeField(D2FieldStrc* pField)
{
#line 139 "D2Common\\src\\DataTbls\\FieldTbls.cpp"
    D2_ASSERT(pField);
    FOG_GetAllocator()->Free(pField);
}
