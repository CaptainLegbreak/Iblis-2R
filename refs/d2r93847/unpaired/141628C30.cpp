// True when 0x141640120 returns 0 for the pointer the object keeps at +0x00.

struct sub_0000000141628C30_Object
{
    void* pTarget;                                   // +0x00
};

int sub_0000000141640120(void* pTarget);   // 0x0000000141640120

// 0x0000000141628C30
bool sub_0000000141628C30(sub_0000000141628C30_Object* pObject)
{
    return sub_0000000141640120(pObject->pTarget) == 0;
}
