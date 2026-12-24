struct View_140EE30B0
{
    const char* p;
    unsigned int n;
};
unsigned int sub_0000000140F1F0C0(const View_140EE30B0* key);   // 0x0000000140F1F0C0

struct Class_140F1EE80
{
    char aUnknown00[0x30];
    void** ppProperties;                    // 0x30
};
struct Object_140F1EE80
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual Class_140F1EE80* GetClass();    // 0x28

    bool SetByIndex(unsigned int nIndex, const void* pValue);
    bool SetNormalizedInnerRadius(const void* pValue);
};
unsigned char sub_00000001407854A0(Object_140F1EE80* pObject, void* pProperty, const void* pValue);   // 0x00000001407854A0
// iblis: differs the callee leaves its result in al and this function tests it; the pointers are named for this property

inline bool Object_140F1EE80::SetByIndex(unsigned int nIndex, const void* pValue)
{
    void* pProperty = GetClass()->ppProperties[nIndex];
    return sub_00000001407854A0(this, pProperty, pValue) != 0;
}
inline unsigned int Index_140F1EE80(const char* szName, unsigned int nLength)
{
    View_140EE30B0 tName = { szName, nLength };
    return sub_0000000140F1F0C0(&tName);
}

// Sets the property "NormalizedInnerRadius", whose index is looked up the first time.
// 0x0000000140F1EE80
bool Object_140F1EE80::SetNormalizedInnerRadius(const void* pValue)
{
    static const unsigned int s_nIndex = Index_140F1EE80("NormalizedInnerRadius", 21);
    return SetByIndex(s_nIndex, pValue);
}
