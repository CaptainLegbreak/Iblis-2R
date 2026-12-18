// Prism DX12 backend (dx12_backend.cpp): calls the COM object's slot 8 on the +0x10 interface and asserts the
// HRESULT succeeded. Written from the disassembly.
#include "D2Assert.h"

struct sub_00000001410ED3B0_Interface;

struct sub_00000001410ED3B0_InterfaceVTable
{
    void* aUnknown[8];
    long (*pfMethod)(sub_00000001410ED3B0_Interface* pThis);   // +0x40
};

struct sub_00000001410ED3B0_Interface
{
    const sub_00000001410ED3B0_InterfaceVTable* pVTable;
};

struct sub_00000001410ED3B0_Object
{
    char _unk0x00[0x10];
    sub_00000001410ED3B0_Interface* pInterface;      // +0x10
};

// 0x00000001410ED3B0
void sub_00000001410ED3B0(void* pBackend, sub_00000001410ED3B0_Object* pObject)
{
    const long hResult = pObject->pInterface->pVTable->pfMethod(pObject->pInterface);
#line 4455 "package_cache\\prism\\2afda49\\runtime\\src\\api\\dx12\\dx12_backend.cpp"
    D2_ASSERT(hResult >= 0);
}
