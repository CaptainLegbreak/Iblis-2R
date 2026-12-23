struct IDeletable_141193D00 { virtual void Destroy(int bFree); };
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* Field_default_instance_;   // 0x0000000141E0F978
extern void* g_00000001417CC910[];   // 0x00000001417CC910
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct D2Object141193D00Strc { const void* pVTable; char pMember[0x10]; IDeletable_141193D00* pFirst; IDeletable_141193D00* pSecond; };
// Destructor: the shared default instance does not own its two children.
// 0x0000000141193D00
void sub_0000000141193D00(D2Object141193D00Strc* pObject)
{
    if (pObject == Field_default_instance_)
    {
        pObject->pVTable = (const void*)g_00000001417CC910;
    }
    else
    {
        pObject->pVTable = (const void*)g_00000001417CC910;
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
