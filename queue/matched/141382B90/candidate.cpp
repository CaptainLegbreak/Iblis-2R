// Copy constructor: copies the plain fields and copy-constructs the three strings.
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct String_141382B90
{
    const char* pData;               // 0x00
    unsigned long long nSize;        // 0x08
    char unk0x10[0x18];

    void CopyConstruct(const String_141382B90& other)
    {
        sub_000000014005CDA0(this, other.pData, other.nSize);
    }
};

struct sub_0000000141382B90_Object
{
    int n0;                          // 0x00
    String_141382B90 tFirst;         // 0x08
    int n30;                         // 0x30
    short n34;                       // 0x34
    int n38;                         // 0x38
    String_141382B90 tSecond;        // 0x40
    int n68;                         // 0x68
    short n6C;                       // 0x6C
    String_141382B90 tThird;         // 0x70
    int n98;                         // 0x98

};

// Copy-constructs the record; LTCG dropped the returned this, so the body is written as a function.
// 0x0000000141382B90
void sub_0000000141382B90(sub_0000000141382B90_Object* pThis, const sub_0000000141382B90_Object* pOther)
{
    pThis->n0 = pOther->n0;
    pThis->tFirst.CopyConstruct(pOther->tFirst);
    pThis->n30 = pOther->n30;
    pThis->n34 = pOther->n34;
    pThis->n38 = pOther->n38;
    pThis->tSecond.CopyConstruct(pOther->tSecond);
    pThis->n68 = pOther->n68;
    pThis->n6C = pOther->n6C;
    pThis->tThird.CopyConstruct(pOther->tThird);
    pThis->n98 = pOther->n98;
}
