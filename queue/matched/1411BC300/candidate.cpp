struct IDeletable_1411BC300 { virtual void Destroy(int bFree); };
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* GetSessionStateResponse_default_instance_;   // 0x0000000141E0FAA8
extern void* g_00000001417D22E0[];   // 0x00000001417D22E0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct D2Object1411BC300Strc { const void* pVTable; char pMember[0x10]; IDeletable_1411BC300* pFirst; IDeletable_1411BC300* pSecond; };
// Destructor: the shared default instance does not own its two children.
// 0x00000001411BC300
void sub_00000001411BC300(D2Object1411BC300Strc* pObject)
{
    if (pObject == GetSessionStateResponse_default_instance_)
    {
        pObject->pVTable = (const void*)g_00000001417D22E0;
    }
    else
    {
        pObject->pVTable = (const void*)g_00000001417D22E0;
        if (pObject->pFirst)
        {
            pObject->pFirst->Destroy(1);
        }
        if (pObject->pSecond)
        {
            pObject->pSecond->Destroy(1);
        }
    }
    sub_0000000140A7CCF0(pObject->pMember);
    *(const void* volatile*)&pObject->pVTable = (const void*)((char*)g_000000014176C5F0);
}
