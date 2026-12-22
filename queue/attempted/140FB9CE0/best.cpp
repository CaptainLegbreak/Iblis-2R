struct View_140F673E0
{
    const char* p;
    unsigned int n;
};
unsigned int sub_0000000140FBBC60(const View_140F673E0* key);   // 0x0000000140FBBC60

struct Class_140FB9CE0
{
    char unk0x00[0x30];
    void** ppProperties;                    // 0x30
};
struct Object_140FB9CE0
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual Class_140FB9CE0* GetClass();    // slot 5

    bool SetPayload(const void* pValue);
};
unsigned char sub_00000001407F65C0(Object_140FB9CE0* pObject, void* pProperty, const void* pValue);   // 0x00000001407F65C0

__forceinline unsigned int Index_140FB9CE0(const char* szName, unsigned int nLength)
{
    View_140F673E0 tName = { szName, nLength };
    return sub_0000000140FBBC60(&tName);
}

// Sets the property "Payload".
// 0x0000000140FB9CE0
bool Object_140FB9CE0::SetPayload(const void* pValue)
{
    static const unsigned int s_nIndex = Index_140FB9CE0("Payload", 7);
    return sub_00000001407F65C0(this, GetClass()->ppProperties[s_nIndex], pValue) != 0;
}
