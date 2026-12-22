struct View_140F673E0
{
    const char* p;
    unsigned int n;
};
unsigned int sub_0000000140FA33F0(const View_140F673E0* key);   // 0x0000000140FA33F0

struct Ref_140FA3050
{
    void* p;
    __forceinline void* Get() const { return p; }
    __forceinline operator void*() const { return p; }
};
struct Refs_140FA3050 { Ref_140FA3050* p; unsigned int n; };
struct List_140FA3050
{
    void** pElements;
    unsigned int nCount;
    __forceinline void*& operator[](unsigned int n) { return pElements[n]; }
    __forceinline void* Get(unsigned int n) const { void* const* p = pElements; p += n; return *p; }
};
struct Class_140FA3050
{
    char unk0x00[0x30];
    union { void** ppProperties; List_140FA3050 tList; Refs_140FA3050 tRefs; };
    __forceinline void** const& Items() const { return ppProperties; }

    __forceinline void* GetProperty(unsigned int nIndex) const { return ppProperties[nIndex]; }
};
struct Object_140FA3050
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual Class_140FA3050* GetClass();    // slot 5

    __forceinline bool SetByIndex(unsigned int n, const void* pValue);
    bool SetRadius(const void* pValue);
};
unsigned char sub_00000001407F65C0(Object_140FA3050* pObject, void* pProperty, const void* pValue);   // 0x00000001407F65C0

__forceinline bool Set_140FA3050(Object_140FA3050* pObject, void* pProperty, const void* pValue) { return sub_00000001407F65C0(pObject, pProperty, pValue) != 0; }
__forceinline bool SetByRef_140FA3050(Object_140FA3050* pObject, void* const& pProperty, const void* pValue) { return sub_00000001407F65C0(pObject, pProperty, pValue) != 0; }
__forceinline bool Object_140FA3050::SetByIndex(unsigned int n, const void* pValue)
{
    void* pProperty = GetClass()->ppProperties[n];
    return sub_00000001407F65C0(this, pProperty, pValue) != 0;
}
__forceinline unsigned int Index_140FA3050(const char* szName, unsigned int nLength)
{
    View_140F673E0 tName = { szName, nLength };
    return sub_0000000140FA33F0(&tName);
}

// Sets the property "Radius".
// 0x0000000140FA3050
bool Object_140FA3050::SetRadius(const void* pValue)
{
    static const unsigned int s_nIndex = Index_140FA3050("Radius", 6);
    const unsigned int& nIndex = s_nIndex;
    void** volatile& pp = *(void** volatile*)&GetClass()->ppProperties;
    return Set_140FA3050(this, pp[nIndex], pValue);
}
