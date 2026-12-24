struct Info_0000000141080220 { char pad0[8]; int nValue; };
struct Config_0000000141080220 { char pad0[0x148]; Info_0000000141080220* pInfo; };
struct Owner_0000000141080220 { char pad0[0xB8]; Config_0000000141080220* pConfig; };
struct Owner_141082060 { 
    void ResetMessage();   // 0x0000000141082060
    void sub_0000000141081D20(int nChannel);   // 0x0000000141081D20
void* pVtable; Owner_0000000141080220* pOwner; char pad10[0x18]; char aMember[8]; };
void sub_000000014106FEC0(void* pMember);   // 0x000000014106FEC0
// iblis: differs this tail call sets only rcx; the other argument registers are left from the previous call

// 0x0000000141080220
void sub_0000000141080220(Owner_141082060* pObject)
{
    pObject->sub_0000000141081D20(pObject->pOwner->pConfig->pInfo->nValue);
    pObject->ResetMessage();
    sub_000000014106FEC0(pObject->aMember);
}
