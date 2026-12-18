// Passes the member at +0x50 and the address of the int argument to 0x141A3DEE0.

struct sub_0000000141A3ED50_Object
{
    char _unk0x00[0x50];
    char tMember;                                    // +0x50
};

int sub_0000000141A3DEE0(void* pMember, int* pValue);   // 0x0000000141A3DEE0

// 0x0000000141A3ED50
int sub_0000000141A3ED50(sub_0000000141A3ED50_Object* pObject, int nValue)
{
    int nCopy = nValue;
    return sub_0000000141A3DEE0(&pObject->tMember, &nCopy);
}
