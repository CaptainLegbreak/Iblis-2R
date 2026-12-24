struct IDeletable_14118BF90 { virtual void Destroy(int bFree); };
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Message;
extern Message* GetAccountStateRequest_default_instance_;   // 0x0000000141D20CB0
extern void* g_00000001416F1B08[];   // 0x00000001416F1B08
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct D2Object14118BF90Strc { const void* pVTable; char pMember[0x10]; IDeletable_14118BF90* pFirst; char pad20[0x8]; IDeletable_14118BF90* pSecond; IDeletable_14118BF90* pThird; };
// Destructor: the shared default instance does not own its three children.
// 0x000000014118BF90
void sub_000000014118BF90(D2Object14118BF90Strc* pObject)
{
    if (pObject == (void*)GetAccountStateRequest_default_instance_)
    {
        pObject->pVTable = (const void*)g_00000001416F1B08;
    }
    else
    {
        pObject->pVTable = (const void*)g_00000001416F1B08;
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
