// Clears the four pointers at +0x00..+0x18 and the one at +0x38.

struct sub_0000000140FBBEE0_Object
{
    void* pField00;                                  // +0x00
    void* pField08;                                  // +0x08
    void* pField10;                                  // +0x10
    void* pField18;                                  // +0x18
    char _unk0x20[0x18];
    void* pField38;                                  // +0x38
};

// 0x0000000140FBBEE0
void sub_0000000140FBBEE0(sub_0000000140FBBEE0_Object* pObject)
{
    pObject->pField00 = nullptr;
    pObject->pField08 = nullptr;
    pObject->pField10 = nullptr;
    pObject->pField18 = nullptr;
    pObject->pField38 = nullptr;
}
