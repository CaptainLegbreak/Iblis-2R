// 0 for a null object, else 0x140360FF0 on the pointer the object keeps at +0x18 (tail call).

struct sub_00000001402EFD00_Object
{
    char _unk0x00[0x18];
    void* pField18;                                  // +0x18
};

int sub_0000000140360FF0(void* pValue);   // 0x0000000140360FF0

// 0x00000001402EFD00
int sub_00000001402EFD00(sub_00000001402EFD00_Object* pObject)
{
    if (!pObject)
    {
        return 0;
    }
    return sub_0000000140360FF0(pObject->pField18);
}
