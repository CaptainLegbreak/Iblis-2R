// ProcessGameLoadBVT.cpp: like 0x140250860 (runs 0x14061CED0 on the object at +0x08 with the client globals'
// member at +0xD2), bracketed by 0x140A0BC10(owner, 0) calls on the 0x140A0BDF0 object.

struct D2ClientGlobalsStrc
{
    char _unk0x00[0xD2];
    char tMember;                                    // +0xD2
};

struct sub_00000001402509D0_Object
{
    void* pUnknown;                                  // +0x00
    void* pTarget;                                   // +0x08
};

void* sub_0000000140A0BDF0();   // 0x0000000140A0BDF0
void sub_0000000140A0BC10(void* pOwner, void* pArg);   // 0x0000000140A0BC10
D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010
void sub_000000014061CED0(void* pObject, void* pUnused);   // 0x000000014061CED0
// iblis: differs this caller passes a second argument in rdx, which 0x14061CED0's body never reads

// 0x00000001402509D0
void sub_00000001402509D0(sub_00000001402509D0_Object* pObject)
{
    void* pOwner = sub_0000000140A0BDF0();
    sub_0000000140A0BC10(pOwner, nullptr);
    sub_000000014061CED0(pObject->pTarget, &sub_0000000140076010_GetClientGlobals()->tMember);
    pOwner = sub_0000000140A0BDF0();
    sub_0000000140A0BC10(pOwner, nullptr);
}
