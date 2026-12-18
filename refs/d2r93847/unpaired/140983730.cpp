// Releases the owned object's +0x100 member and the object (0x140972CD0), then clears the pointer. Written from the
// disassembly.

struct sub_0000000140983730_Object
{
    char _unk0x000[0x100];
    void* pMember;                                   // +0x100
};

struct sub_0000000140983730_Self
{
    sub_0000000140983730_Object* pObject;            // +0x00
};

void sub_0000000140972CD0(void* pObject);   // 0x0000000140972CD0

// 0x0000000140983730
void sub_0000000140983730(sub_0000000140983730_Self* pSelf)
{
    sub_0000000140972CD0(pSelf->pObject->pMember);
    sub_0000000140972CD0(pSelf->pObject);
    pSelf->pObject = nullptr;
}
