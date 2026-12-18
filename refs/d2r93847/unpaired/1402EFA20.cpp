// Forwards its first argument and the pointer its second keeps at +0x70 to 0x1403269D0 (tail call).

struct sub_00000001402EFA20_Object
{
    char _unk0x00[0x70];
    void* pField70;                                  // +0x70
};

int sub_00000001403269D0(void* pArg, void* pValue);   // 0x00000001403269D0

// 0x00000001402EFA20
int sub_00000001402EFA20(void* pArg, sub_00000001402EFA20_Object* pObject)
{
    return sub_00000001403269D0(pArg, pObject->pField70);
}
