// Passes the object's id (0x14104C1F0) and the table entry nIndex of +0x228 to 0x141046C40. Written from the
// disassembly.

struct sub_000000014104C1C0_Object
{
    char _unk0x000[0x228];
    int* pTable228;                                  // +0x228
};

int sub_000000014104C1F0(sub_000000014104C1C0_Object* pObject);   // 0x000000014104C1F0
void sub_0000000141046C40(int nId, int nValue);   // 0x0000000141046C40
// iblis: differs the id is passed as a full int loaded from the table here

// 0x000000014104E0C0
void sub_000000014104E0C0(sub_000000014104C1C0_Object* pObject, unsigned int nIndex)
{
    sub_0000000141046C40(pObject->pTable228[nIndex], sub_000000014104C1F0(pObject));
}
