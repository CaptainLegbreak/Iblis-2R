struct IDeletable_141166420 { virtual void Destroy(int bFree); };
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* AssignRoleRequest_default_instance_;   // 0x0000000141D20B78
extern void* g_00000001416EC010[];   // 0x00000001416EC010
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct D2Object141166420Strc { const void* pVTable; char pMember[0x10]; IDeletable_141166420* pFirst; IDeletable_141166420* pSecond; IDeletable_141166420* pThird; };
// Destructor: the shared default instance does not own its three children.
// 0x0000000141166420
void sub_0000000141166420(D2Object141166420Strc* pObject)
{
    if (pObject == AssignRoleRequest_default_instance_)
    {
        pObject->pVTable = (const void*)((char*)g_00000001416EC010);
    }
    else
    {
        pObject->pVTable = (const void*)((char*)g_00000001416EC010);
        if (pObject->pFirst)
        {
            pObject->pFirst->Destroy(1);
        }
        if (pObject->pSecond)
        {
            pObject->pSecond->Destroy(1);
        }
        if (pObject->pThird)
        {
            pObject->pThird->Destroy(1);
        }
    }
    sub_0000000140A02FE0(pObject->pMember);
    *(const void* volatile*)&pObject->pVTable = (const void*)((char*)g_000000014167F0C8);
}
