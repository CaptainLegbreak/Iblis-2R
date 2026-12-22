// Looks up the "ValueType" reflection id once, then hands the object's entry of that type and the argument's
// field 0x14 to 0x1407F65C0, and finishes through 0x1407EC940.
struct View_140F673E0{const char*p;unsigned n;};
unsigned sub_0000000140F7A0E0(const View_140F673E0* key);   // 0x0000000140F7A0E0

struct TypeTable_140F7C5B0
{
    unsigned char pad00[0x30];
    void** ppEntries;                       // 0x30
};
struct Arg_140F7C5B0
{
    unsigned char pad00[0x14];
    int nValue;                             // 0x14
};
class Object_140F7C5B0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual TypeTable_140F7C5B0* GetTypeTable();
    char pad008[0x144 - 0x08];
    int nCurrent;                           // 0x144
};
__declspec(noalias) void sub_00000001407F65C0(Object_140F7C5B0* pObject, void* pEntry, int* pValue);   // 0x00000001407F65C0
void sub_00000001407EC940();   // 0x00000001407EC940

// Not original: noalias on the callees says what the link knew of their bodies, that they reach none of the memory this
// function keeps in registers across the calls.
// 0x0000000140F7C5B0
void sub_0000000140F7C5B0(Object_140F7C5B0* pObject, Arg_140F7C5B0* pArg)
{
    int nValue = pArg->nValue;
    if (pObject->nCurrent != nValue)
    {
    static unsigned s_nValueType = []() { View_140F673E0 tName = { "ValueType", 9 }; return sub_0000000140F7A0E0(&tName); }();
    unsigned nId = s_nValueType;
    sub_00000001407F65C0(pObject, pObject->GetTypeTable()->ppEntries[nId], &nValue);
    }
    ((void (*)(void*))sub_00000001407EC940)(pObject);
}
