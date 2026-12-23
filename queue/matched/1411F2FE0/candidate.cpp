struct IDeletable_1411F2FE0 { virtual void Destroy(int bFree); };
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* PrivacyLevelChangedNotification_default_instance_;   // 0x0000000141E0FCC8
extern void* g_00000001417DA768[];   // 0x00000001417DA768
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct D2Object1411F2FE0Strc { const void* pVTable; char pMember[0x10]; IDeletable_1411F2FE0* pFirst; IDeletable_1411F2FE0* pSecond; IDeletable_1411F2FE0* pThird; };
// Destructor: the shared default instance does not own its three children.
// 0x00000001411F2FE0
void sub_00000001411F2FE0(D2Object1411F2FE0Strc* pObject)
{
    if (pObject == PrivacyLevelChangedNotification_default_instance_)
    {
        pObject->pVTable = (const void*)g_00000001417DA768;
    }
    else
    {
        pObject->pVTable = (const void*)g_00000001417DA768;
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
