// Looks up the "ValueType" reflection id once, then hands the object's entry of that type and the argument's
// field 0x14 to 0x1407854A0, and finishes through 0x14077B820.
struct View_140EE30B0{const char*p;unsigned n;};
unsigned sub_0000000140EF5DB0(const View_140EE30B0* key);   // 0x0000000140EF5DB0

struct TypeTable_140EF8280
{
    unsigned char pad00[0x30];
    void** ppEntries;                       // 0x30
};
struct Arg_140EF8280
{
    unsigned char pad00[0x14];
    int nValue;                             // 0x14
};
class Object_140EF8280
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual TypeTable_140EF8280* GetTypeTable();
    char pad008[0x144 - 0x08];
    int nCurrent;                           // 0x144
};
__declspec(noalias) void sub_00000001407854A0(Object_140EF8280* pObject, void* pEntry, int* pValue);   // 0x00000001407854A0
void sub_000000014077B820();   // 0x000000014077B820

// Not original: noalias on the callees says what the link knew of their bodies, that they reach none of the memory this
// function keeps in registers across the calls.
// 0x0000000140EF8280
void sub_0000000140EF8280(Object_140EF8280* pObject, Arg_140EF8280* pArg)
{
    int nValue = pArg->nValue;
    if (pObject->nCurrent != nValue)
    {
    static unsigned s_nValueType = []() { View_140EE30B0 tName = { "ValueType", 9 }; return sub_0000000140EF5DB0(&tName); }();
    unsigned nId = s_nValueType;
    sub_00000001407854A0(pObject, pObject->GetTypeTable()->ppEntries[nId], &nValue);
    }
    ((void (*)(void*))sub_000000014077B820)(pObject);
}
