struct IDeletable_1411EB6F0 { virtual void Destroy(int bFree); };
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* UnassignRoleRequest_default_instance_;   // 0x0000000141E0FCF8
extern void* g_00000001417D9600[];   // 0x00000001417D9600
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct D2Object1411EB6F0Strc { const void* pVTable; char pMember[0x10]; IDeletable_1411EB6F0* pFirst; IDeletable_1411EB6F0* pSecond; IDeletable_1411EB6F0* pThird; };
// Destructor: the shared default instance does not own its three children.
// 0x00000001411EB6F0
void sub_00000001411EB6F0(D2Object1411EB6F0Strc* pObject)
{
    if (pObject == UnassignRoleRequest_default_instance_)
    {
        pObject->pVTable = (const void*)g_00000001417D9600;
    }
    else
    {
        pObject->pVTable = (const void*)g_00000001417D9600;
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
