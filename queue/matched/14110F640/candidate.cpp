struct IDeletable_14110F640 { virtual void Destroy(int bFree); };
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* Field_default_instance_;   // 0x0000000141D20720
extern void* g_00000001416DF278[];   // 0x00000001416DF278
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct D2Object14110F640Strc { const void* pVTable; char pMember[0x10]; IDeletable_14110F640* pFirst; IDeletable_14110F640* pSecond; };
// Destructor: the shared default instance does not own its two children.
// 0x000000014110F640
void sub_000000014110F640(D2Object14110F640Strc* pObject)
{
    if (pObject == Field_default_instance_)
    {
        pObject->pVTable = (const void*)g_00000001416DF278;
    }
    else
    {
        pObject->pVTable = (const void*)g_00000001416DF278;
        if (pObject->pFirst)
        {
            pObject->pFirst->Destroy(1);
        }
        if (pObject->pSecond)
        {
            pObject->pSecond->Destroy(1);
        }
    }
    sub_0000000140A02FE0(pObject->pMember);
    *(const void* volatile*)&pObject->pVTable = (const void*)((char*)g_000000014167F0C8);
}
