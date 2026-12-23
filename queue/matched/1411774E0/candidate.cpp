struct IDeletable_1411774E0 { virtual void Destroy(int bFree); };
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* Identity_default_instance_;   // 0x0000000141E0F938
extern void* g_00000001417CAB10[];   // 0x00000001417CAB10
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct D2Object1411774E0Strc { const void* pVTable; char pMember[0x10]; IDeletable_1411774E0* pFirst; IDeletable_1411774E0* pSecond; };
// Destructor: the shared default instance does not own its two children.
// 0x00000001411774E0
void sub_00000001411774E0(D2Object1411774E0Strc* pObject)
{
    if (pObject == Identity_default_instance_)
    {
        pObject->pVTable = (const void*)g_00000001417CAB10;
    }
    else
    {
        pObject->pVTable = (const void*)g_00000001417CAB10;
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
