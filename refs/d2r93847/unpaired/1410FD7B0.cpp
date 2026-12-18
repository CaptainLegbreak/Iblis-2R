struct sub_00000001410FD7B0_Object
{
    char _unk0x00[0x90];
    void* pValue;                                    // +0x90
};

unsigned char sub_00000001410FCAC0(void* pArg, sub_00000001410FD7B0_Object* pObject);   // 0x00000001410FCAC0

// 0x00000001410FD7B0
int sub_00000001410FD7B0(void* pArg, sub_00000001410FD7B0_Object* pObject)
{
    void* pValue = pObject->pValue;
    int nResult = sub_00000001410FCAC0(pArg, pObject);
    if (!pValue)
    {
        nResult = 0;
    }

    return nResult;
}
