struct IDeletable_1412107D0 { virtual void Destroy(int bFree); };
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Message;
extern Message* GetAccountStateRequest_default_instance_;   // 0x0000000141E0FEE8
// iblis: differs only its address is compared with the object being destroyed; the other unit declares its type
extern void* g_00000001417DECE8[];   // 0x00000001417DECE8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct D2Object1412107D0Strc { const void* pVTable; char pMember[0x10]; IDeletable_1412107D0* pFirst; char pad20[0x8]; IDeletable_1412107D0* pSecond; IDeletable_1412107D0* pThird; };
// Destructor: the shared default instance does not own its three children.
// 0x00000001412107D0
void sub_00000001412107D0(D2Object1412107D0Strc* pObject)
{
    if (pObject == (void*)GetAccountStateRequest_default_instance_)
    {
        pObject->pVTable = (const void*)g_00000001417DECE8;
    }
    else
    {
        pObject->pVTable = (const void*)g_00000001417DECE8;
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
