struct IDeletable_14116E7A0 { virtual void Destroy(int bFree); };
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* PrivacyLevelChangedNotification_default_instance_;   // 0x0000000141D20A80
extern void* g_00000001416EC9A8[];   // 0x00000001416EC9A8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct D2Object14116E7A0Strc { const void* pVTable; char pMember[0x10]; IDeletable_14116E7A0* pFirst; IDeletable_14116E7A0* pSecond; IDeletable_14116E7A0* pThird; };
// Destructor: the shared default instance does not own its three children.
// 0x000000014116E7A0
void sub_000000014116E7A0(D2Object14116E7A0Strc* pObject)
{
    if (pObject == PrivacyLevelChangedNotification_default_instance_)
    {
        pObject->pVTable = (const void*)g_00000001416EC9A8;
    }
    else
    {
        pObject->pVTable = (const void*)g_00000001416EC9A8;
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
