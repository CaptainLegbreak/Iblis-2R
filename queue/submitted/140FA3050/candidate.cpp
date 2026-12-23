struct View_140F673E0
{
    const char* p;
    unsigned int n;
};
unsigned int sub_0000000140FA33F0(const View_140F673E0* key);   // 0x0000000140FA33F0

struct Class_140FA3050
{
    char aUnknown00[0x30];
    void** ppProperties;                    // 0x30
};
struct Object_140FA3050
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual Class_140FA3050* GetClass();    // 0x28

    bool SetByIndex(unsigned int nIndex, const void* pValue);
    bool SetRadius(const void* pValue);
};
unsigned char sub_00000001407F65C0(Object_140FA3050* pObject, void* pProperty, const void* pValue);   // 0x00000001407F65C0
// iblis: differs the callee leaves its result in al and this function tests it; the pointers are named for this property

inline bool Object_140FA3050::SetByIndex(unsigned int nIndex, const void* pValue)
{
    void* pProperty = GetClass()->ppProperties[nIndex];
    return sub_00000001407F65C0(this, pProperty, pValue) != 0;
}
inline unsigned int Index_140FA3050(const char* szName, unsigned int nLength)
{
    View_140F673E0 tName = { szName, nLength };
    return sub_0000000140FA33F0(&tName);
}

// Sets the property "Radius", whose index is looked up the first time.
// 0x0000000140FA3050
bool Object_140FA3050::SetRadius(const void* pValue)
{
    static const unsigned int s_nIndex = Index_140FA3050("Radius", 6);
    return SetByIndex(s_nIndex, pValue);
}
