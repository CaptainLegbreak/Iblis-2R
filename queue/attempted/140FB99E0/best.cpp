#include <cstring>
#pragma intrinsic(strlen)

struct Entry_140FB99E0
{
    char pad[0x30];
    const char* name;                       // 0x30
};
struct Registry_140FB99E0
{
    char pad[0x1c];
    unsigned int base;                      // 0x1C
    Entry_140FB99E0** p;                           // 0x20
    unsigned int n;                         // 0x28
};
extern Registry_140FB99E0* g_0000000141E0F0A8;   // 0x0000000141E0F0A8
// iblis: differs this function dereferences the global as a registry pointer; the earlier long long declaration represents the same 64-bit storage.
extern int g_0000000141D38140;   // 0x0000000141D38140

// The property index of a name: the registry's base plus the name's position, or the default position when absent
// (0x140FBBC60's lookup, inlined here).
__forceinline unsigned int Index_140FB99E0(const char* szName, unsigned int nLength)
{
    Registry_140FB99E0* r = g_0000000141E0F0A8;
    Entry_140FB99E0** entries = r->p;
    unsigned int count = r->n;
    unsigned int index;
    for (index = 0; index < count; ++index)
    {
        const char* name = entries[index]->name;
        if (name)
        {
            unsigned int length = static_cast<unsigned int>(strlen(name));
            if (nLength == length && !memcmp(szName, name, length))
                goto found;
        }
    }
    index = g_0000000141D38140;
found:
    return r->base + index;
}

struct Class_140FB99E0
{
    char unk0x00[0x30];
    void** ppProperties;                    // 0x30
};
struct Object_140FB99E0
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual Class_140FB99E0* GetClass();           // slot 5

    bool SetValuesF4(const void* pValue);
};
unsigned char sub_00000001407F65C0(Object_140FB99E0* pObject, void* pProperty, const void* pValue);   // 0x00000001407F65C0

// Sets the property "ValuesF4".
// 0x0000000140FB99E0
bool Object_140FB99E0::SetValuesF4(const void* pValue)
{
    static const unsigned int s_nIndex = Index_140FB99E0("ValuesF4", 8);
    return sub_00000001407F65C0(this, GetClass()->ppProperties[s_nIndex], pValue) != 0;
}
