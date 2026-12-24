// Looks up the "ValueType" reflection id once, then hands the object's entry of that type and the argument's
// field 0x14 to 0x1407854A0, and finishes through 0x14077B820.
struct View_140EE30B0{const char*p;unsigned n;};
unsigned sub_0000000140EF9440(const View_140EE30B0* key);   // 0x0000000140EF9440

struct TypeTable_140EFAB00
{
    unsigned char pad00[0x30];
    void** ppEntries;                       // 0x30
};
struct Arg_140EFAB00
{
    unsigned char pad00[0x14];
    int nValue;                             // 0x14
};
class Object_140EFAB00
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual TypeTable_140EFAB00* GetTypeTable();
};
__declspec(noalias) void sub_00000001407854A0(Object_140EFAB00* pObject, void* pEntry, int* pValue);   // 0x00000001407854A0
void sub_000000014077B820();   // 0x000000014077B820

// Not original: noalias on the callees says what the link knew of their bodies, that they reach none of the memory this
// function keeps in registers across the calls.
// 0x0000000140EFAB00
void sub_0000000140EFAB00(Object_140EFAB00* pObject, Arg_140EFAB00* pArg)
{
    int nValue = pArg->nValue;
    static unsigned s_nValueType = []() { View_140EE30B0 tName = { "ValueType", 9 }; return sub_0000000140EF9440(&tName); }();
    unsigned nId = s_nValueType;
    sub_00000001407854A0(pObject, pObject->GetTypeTable()->ppEntries[nId], &nValue);
    ((void (*)(void*))sub_000000014077B820)(pObject);
}
