// Stores the object's byte at +0x08 into the settings through 0x140E37CD0.

struct sub_0000000140F24590_Object
{
    void* pUnknown;                                  // +0x00
    unsigned char nValue;                            // +0x08
};

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140E37CD0(unsigned char* pSettings, unsigned char nValue);   // 0x0000000140E37CD0

// 0x0000000140F24590
void sub_0000000140F24590(sub_0000000140F24590_Object* pObject)
{
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140E37CD0(pSettings, pObject->nValue);
}
