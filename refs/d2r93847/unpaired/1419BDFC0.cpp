// 0x00000001419BDFC0  constructor (D2R-only): vtable 0x1420709E8, the owner at +0x08, and the member at +0x10
// built from the string view in the third argument (Assign 0x140076190); returns the object.

typedef unsigned long long Size;

struct sub_00000001419BDFC0_Member
{
    void* pValue;                                      // +0x00

    void Assign(const char* szString, Size nLength);   // 0x0000000140076190

    sub_00000001419BDFC0_Member(const char* szString, Size nLength)
    {
        Assign(szString, nLength);
    }
};

struct sub_00000001419BDFC0_Range
{
    const char* szString;                              // +0x00
    Size nLength;                                      // +0x08
};

extern const void* const g_00000001420709E8;   // 0x00000001420709E8

struct Unk_1419BDFC0
{
    const void* pVtable;                               // +0x00
    void* pOwner;                                      // +0x08
    sub_00000001419BDFC0_Member tMember;               // +0x10

    Unk_1419BDFC0(void* pNewOwner, const sub_00000001419BDFC0_Range& tRange);
};

// 0x00000001419BDFC0
Unk_1419BDFC0::Unk_1419BDFC0(void* pNewOwner, const sub_00000001419BDFC0_Range& tRange)
    : pVtable(&g_00000001420709E8), pOwner(pNewOwner), tMember(tRange.szString, tRange.nLength)
{
}
