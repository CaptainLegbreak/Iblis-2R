struct sub_000000014104C1C0_Object
{
    char _unk0x000[0x1A0];
    unsigned short nId;                              // +0x1A0
};

int sub_000000014104C1F0(sub_000000014104C1C0_Object* pObject);   // 0x000000014104C1F0
void sub_0000000141046C40(unsigned short nId, int nValue);   // 0x0000000141046C40

// 0x000000014104C1C0
void sub_000000014104C1C0(sub_000000014104C1C0_Object* pObject)
{
    sub_0000000141046C40(pObject->nId, sub_000000014104C1F0(pObject));
}
