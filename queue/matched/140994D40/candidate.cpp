// Calls sub_0000000140997740 and then sub_00000001409949C0 on the object.
void sub_0000000140997740(void* pObject);   // 0x0000000140997740
void sub_00000001409949C0(void* pObject);   // 0x00000001409949C0
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers

// 0x0000000140994D40
void sub_0000000140994D40(void* pObject)
{
    sub_0000000140997740(pObject);
    return sub_00000001409949C0(pObject);
}
