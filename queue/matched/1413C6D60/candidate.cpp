struct Object_1413C6D60;

long long sub_00000001413B58A0(Object_1413C6D60* pObject);   // 0x00000001413B58A0
long long sub_00000001413BDE50(Object_1413C6D60* pObject);   // 0x00000001413BDE50

// 0x00000001413C6D60
long long sub_00000001413C6D60(char* pInterface)
{
    Object_1413C6D60* pObject = (Object_1413C6D60*)(pInterface - 0x50);
    long long nCount = sub_00000001413B58A0(pObject);
    if (!nCount)
        return 0;
    return nCount * 64 - sub_00000001413BDE50(pObject);
}
