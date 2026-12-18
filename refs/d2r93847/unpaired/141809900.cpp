struct sub_0000000141809900_Object
{
    const void* pVTable;                             // +0x00
    char tMember[0x8];                               // +0x08
};

void sub_0000000141809AC0(sub_0000000141809900_Object* pObject);   // 0x0000000141809AC0
void sub_00000001400D84F0(void* pMember);   // 0x00000001400D84F0
extern const void* const g_0000000142028770;   // 0x0000000142028770

// Destructor written as a plain function.
// 0x0000000141809900
void sub_0000000141809900(sub_0000000141809900_Object* pObject)
{
    pObject->pVTable = &g_0000000142028770;
    sub_0000000141809AC0(pObject);
    sub_00000001400D84F0(pObject->tMember);
}
