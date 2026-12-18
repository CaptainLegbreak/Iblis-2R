// Calls slot 1 of the +0x30 object, releases the +0x38 member (0x141C12AD0), then calls its own slot 13. Written
// from the disassembly.

struct sub_0000000141BE7F50_Member;

struct sub_0000000141BE7F50_MemberVTable
{
    void* pUnknown;
    void (*pfRelease)(sub_0000000141BE7F50_Member* pThis);   // +0x08
};

struct sub_0000000141BE7F50_Member
{
    const sub_0000000141BE7F50_MemberVTable* pVTable;
};

struct sub_0000000141BE7F50_Self;

struct sub_0000000141BE7F50_SelfVTable
{
    void* aUnknown[13];
    void (*pfOnReleased)(sub_0000000141BE7F50_Self* pThis);   // +0x68
};

struct sub_0000000141BE7F50_Self
{
    const sub_0000000141BE7F50_SelfVTable* pVTable;  // +0x00
    char _unk0x08[0x28];
    sub_0000000141BE7F50_Member* pMember;            // +0x30
    void* pHandle;                                   // +0x38
};

void sub_0000000141C12AD0(void* pHandle);   // 0x0000000141C12AD0

// 0x0000000141BE7F50
void sub_0000000141BE7F50(sub_0000000141BE7F50_Self* pSelf)
{
    pSelf->pMember->pVTable->pfRelease(pSelf->pMember);
    sub_0000000141C12AD0(pSelf->pHandle);
    pSelf->pVTable->pfOnReleased(pSelf);
}
