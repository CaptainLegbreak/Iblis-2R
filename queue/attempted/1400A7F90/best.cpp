struct sub_00000001400A7F90_Object
{
    void* pUnknown;                   // +0x00
    void (*pfnCallback)(int nValue);  // +0x08
};

// 0x00000001400A7F90
void sub_00000001400A7F90(sub_00000001400A7F90_Object pObject, const int& nValue)
{
    pObject.pfnCallback(nValue);
}
