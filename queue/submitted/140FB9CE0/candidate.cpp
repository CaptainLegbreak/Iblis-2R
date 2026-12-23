struct View_140F673E0
{
    const char* p;
    unsigned int n;
};
unsigned int sub_0000000140FBBC60(const View_140F673E0* key);   // 0x0000000140FBBC60

struct Class_140FB9CE0
{
    char aUnknown00[0x30];
    void** ppProperties;                    // 0x30
};
struct Object_140FB9CE0
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual Class_140FB9CE0* GetClass();    // 0x28

    bool SetByIndex(unsigned int nIndex, const void* pValue);
    bool SetPayload(const void* pValue);
};
unsigned char sub_00000001407F65C0(Object_140FB9CE0* pObject, void* pProperty, const void* pValue);   // 0x00000001407F65C0
// iblis: differs the callee leaves its result in al and this function tests it; the pointers are named for this property

inline bool Object_140FB9CE0::SetByIndex(unsigned int nIndex, const void* pValue)
{
    void* pProperty = GetClass()->ppProperties[nIndex];
    return sub_00000001407F65C0(this, pProperty, pValue) != 0;
}
inline unsigned int Index_140FB9CE0(const char* szName, unsigned int nLength)
{
    View_140F673E0 tName = { szName, nLength };
    return sub_0000000140FBBC60(&tName);
}

// Sets the property "Payload", whose index is looked up the first time.
// 0x0000000140FB9CE0
bool Object_140FB9CE0::SetPayload(const void* pValue)
{
    static const unsigned int s_nIndex = Index_140FB9CE0("Payload", 7);
    return SetByIndex(s_nIndex, pValue);
}
