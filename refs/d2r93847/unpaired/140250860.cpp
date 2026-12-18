// ProcessGameLoadBVT.cpp: runs 0x14061CED0 on the object at +0x08, with the client globals' member at +0xD2.

struct D2ClientGlobalsStrc
{
    char _unk0x00[0xD2];
    char tMember;                                    // +0xD2
};

struct sub_0000000140250860_Object
{
    void* pUnknown;                                  // +0x00
    void* pTarget;                                   // +0x08
};

D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010
void sub_000000014061CED0(void* pObject, void* pUnused);   // 0x000000014061CED0
// iblis: differs this caller passes a second argument in rdx, which 0x14061CED0's body never reads

// 0x0000000140250860
void sub_0000000140250860(sub_0000000140250860_Object* pObject)
{
    sub_000000014061CED0(pObject->pTarget, &sub_0000000140076010_GetClientGlobals()->tMember);
}
