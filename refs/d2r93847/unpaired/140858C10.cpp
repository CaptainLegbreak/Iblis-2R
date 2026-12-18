// Passes the value at +0x90 and 0x1408562F0's result (with an out slot) to 0x140858C50, then runs 0x140855B00.
// Written from the disassembly.

struct sub_0000000140858C10_Object
{
    char _unk0x00[0x90];
    int n90;                                         // +0x90
};

void* sub_00000001408562F0(sub_0000000140858C10_Object* pObject, void* pOut);   // 0x00000001408562F0
void sub_0000000140858C50(sub_0000000140858C10_Object* pObject, int nValue, void* pResult);   // 0x0000000140858C50
void sub_0000000140855B00(sub_0000000140858C10_Object* pObject);   // 0x0000000140855B00

// 0x0000000140858C10
void sub_0000000140858C10(sub_0000000140858C10_Object* pObject)
{
    {
        unsigned long long tOut;
        void* pResult = sub_00000001408562F0(pObject, &tOut);
        sub_0000000140858C50(pObject, pObject->n90, pResult);
    }
    sub_0000000140855B00(pObject);
}
