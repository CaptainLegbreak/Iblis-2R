struct IDeletable_1411E0E90 { virtual void Destroy(int bFree); };
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* CreateChannelRequest_default_instance_;   // 0x0000000141E0FCF0
extern void* g_00000001417D9CA0[];   // 0x00000001417D9CA0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct D2Object1411E0E90Strc { const void* pVTable; char pMember[0x10]; IDeletable_1411E0E90* pFirst; IDeletable_1411E0E90* pSecond; };
// Destructor: the shared default instance does not own its two children.
// 0x00000001411E0E90
void sub_00000001411E0E90(D2Object1411E0E90Strc* pObject)
{
    if (pObject == CreateChannelRequest_default_instance_)
    {
        pObject->pVTable = (const void*)g_00000001417D9CA0;
    }
    else
    {
        pObject->pVTable = (const void*)g_00000001417D9CA0;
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
