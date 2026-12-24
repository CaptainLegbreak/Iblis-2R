struct D2Object140EF8250Strc
{
    char pad0x00[0x280];
    char tMember[8];                    // 0x280
};

void sub_0000000140782400(void* pMember);   // 0x0000000140782400
void sub_000000014077B820(void* pObject);   // 0x000000014077B820
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140EF8250
bool sub_0000000140EF8250(D2Object140EF8250Strc* pObject)
{
    sub_0000000140782400(pObject->tMember);
    sub_000000014077B820(pObject);
    return true;
}
