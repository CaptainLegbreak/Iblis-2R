struct sub_00000001407BBDA0_Object { char aPad[0x18]; float fRate; };

void sub_00000001403C9A10(sub_00000001407BBDA0_Object* pObject, unsigned __int64 nValue);   // 0x00000001403C9A10

// 0x00000001407BBDA0
void sub_00000001407BBDA0(sub_00000001407BBDA0_Object* pObject, unsigned __int64 nValue)
{
    sub_00000001403C9A10(pObject, (unsigned __int64)((float)nValue / pObject->fRate + 0.5f));
}
