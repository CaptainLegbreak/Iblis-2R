// Calls sub_0000000140924B70 and then sub_0000000140921DF0 on the object.
void sub_0000000140924B70(void* pObject);   // 0x0000000140924B70
void sub_0000000140921DF0(void* pObject);   // 0x0000000140921DF0
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers

// 0x0000000140922170
void sub_0000000140922170(void* pObject)
{
    sub_0000000140924B70(pObject);
    return sub_0000000140921DF0(pObject);
}
