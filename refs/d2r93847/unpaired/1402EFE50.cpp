// 0 for a null object (second argument), else 0x140361070 with the first argument and the pointer the object keeps
// at +0x18 (tail call).

struct sub_00000001402EFE50_Object
{
    char _unk0x00[0x18];
    void* pField18;                                  // +0x18
};

int sub_0000000140361070(void* pArg, void* pValue);   // 0x0000000140361070

// 0x00000001402EFE50
int sub_00000001402EFE50(void* pArg, sub_00000001402EFE50_Object* pObject)
{
    if (!pObject)
    {
        return 0;
    }
    return sub_0000000140361070(pArg, pObject->pField18);
}
