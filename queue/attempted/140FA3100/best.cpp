#include <cstring>
#pragma intrinsic(strlen)
struct View_140F673E0{const char*p;volatile unsigned n;};
unsigned sub_0000000140FA33F0(const View_140F673E0* key);   // 0x0000000140FA33F0

struct Class_140FA3100
{
    char pad00[0x30];
    void** ppProperties;            // 0x30
};

struct Object_140FA3100
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual Class_140FA3100* GetClass();     // 0x28
};

char sub_00000001407F65C0(Object_140FA3100* pObject, void* pProperty, void* pValue);   // 0x00000001407F65C0

// Reads the object's "InnerRadius" property into pValue (the property index is looked up once).
// 0x0000000140FA3100
bool sub_0000000140FA3100(Object_140FA3100* pThis, void* pValue)
{
    static unsigned s_nIndex = sub_0000000140FA33F0(&View_140F673E0{ "InnerRadius", 11 });
    return sub_00000001407F65C0(pThis, pThis->GetClass()->ppProperties[s_nIndex], pValue) != 0;
}
