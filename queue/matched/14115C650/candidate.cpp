struct IDeletable_14115C650 { virtual void Destroy(int bFree); };
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* CreateChannelRequest_default_instance_;   // 0x0000000141D20B00
extern void* g_00000001416EBD18[];   // 0x00000001416EBD18
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct D2Object14115C650Strc { const void* pVTable; char pMember[0x10]; IDeletable_14115C650* pFirst; IDeletable_14115C650* pSecond; };
// Destructor: the shared default instance does not own its two children.
// 0x000000014115C650
void sub_000000014115C650(D2Object14115C650Strc* pObject)
{
    if (pObject == CreateChannelRequest_default_instance_)
    {
        pObject->pVTable = (const void*)g_00000001416EBD18;
    }
    else
    {
        pObject->pVTable = (const void*)g_00000001416EBD18;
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
