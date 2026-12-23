struct IDeletable_1411EAC60 { virtual void Destroy(int bFree); };
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* AssignRoleRequest_default_instance_;   // 0x0000000141E0FD50
extern void* g_00000001417D9308[];   // 0x00000001417D9308
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct D2Object1411EAC60Strc { const void* pVTable; char pMember[0x10]; IDeletable_1411EAC60* pFirst; IDeletable_1411EAC60* pSecond; IDeletable_1411EAC60* pThird; };
// Destructor: the shared default instance does not own its three children.
// 0x00000001411EAC60
void sub_00000001411EAC60(D2Object1411EAC60Strc* pObject)
{
    if (pObject == AssignRoleRequest_default_instance_)
    {
        pObject->pVTable = (const void*)((char*)g_00000001417D9308);
    }
    else
    {
        pObject->pVTable = (const void*)((char*)g_00000001417D9308);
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
    sub_0000000140A7CCF0(pObject->pMember);
    *(const void* volatile*)&pObject->pVTable = (const void*)((char*)g_000000014176C5F0);
}
