struct IDeletable_1410F3030 { virtual void Destroy(int bFree); };
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* Identity_default_instance_;   // 0x0000000141D20718
extern void* g_00000001416DD5B8[];   // 0x00000001416DD5B8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct D2Object1410F3030Strc { const void* pVTable; char pMember[0x10]; IDeletable_1410F3030* pFirst; IDeletable_1410F3030* pSecond; };
// Destructor: the shared default instance does not own its two children.
// 0x00000001410F3030
void sub_00000001410F3030(D2Object1410F3030Strc* pObject)
{
    if (pObject == Identity_default_instance_)
    {
        pObject->pVTable = (const void*)g_00000001416DD5B8;
    }
    else
    {
        pObject->pVTable = (const void*)g_00000001416DD5B8;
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
