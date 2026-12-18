// Runs 0x14162E290 on the object, then returns its int at +0x98.

struct sub_000000014162E1D0_Object
{
    char _unk0x00[0x98];
    int nField98;                                    // +0x98
};

void sub_000000014162E290(sub_000000014162E1D0_Object* pObject);   // 0x000000014162E290

// 0x000000014162E1D0
int sub_000000014162E1D0(sub_000000014162E1D0_Object* pObject)
{
    sub_000000014162E290(pObject);
    return pObject->nField98;
}
