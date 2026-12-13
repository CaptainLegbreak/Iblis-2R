struct Object_1414553A0;

long long sub_0000000141443EE0(Object_1414553A0* pObject);   // 0x0000000141443EE0
long long sub_000000014144C490(Object_1414553A0* pObject);   // 0x000000014144C490

// 0x00000001414553A0
long long sub_00000001414553A0(char* pInterface)
{
    Object_1414553A0* pObject = (Object_1414553A0*)(pInterface - 0x50);
    long long nCount = sub_0000000141443EE0(pObject);
    if (!nCount)
        return 0;
    return nCount * 64 - sub_000000014144C490(pObject);
}
