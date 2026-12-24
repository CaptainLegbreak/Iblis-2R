// Constructor of a named algorithm object: the base sets the name to "unknown", then the member is built and the derived vtable set.
extern void* g_0000000141726AB8[];   // 0x0000000141726AB8
extern void* g_0000000141726A40[];   // 0x0000000141726A40

void String_140B46CB0(void* pMember);   // 0x0000000140B46FA0

struct sub_00000001413BA170_Object
{
    void** pVtbl;           // +0x00
    const char* szName;     // +0x08
    char aMember[0x08];     // +0x10
};

// 0x00000001413BA170
sub_00000001413BA170_Object* sub_00000001413BA170(sub_00000001413BA170_Object* pThis)
{
    pThis->szName = "unknown";
    pThis->pVtbl = g_0000000141726AB8;
    String_140B46CB0(pThis->aMember);
    pThis->pVtbl = g_0000000141726A40;
    return pThis;
}
