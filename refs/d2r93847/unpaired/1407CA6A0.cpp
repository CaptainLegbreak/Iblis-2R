// Passes a copy of the 16-byte value at +0x08, the id and the pointer behind the third argument to 0x1407C9600.

struct sub_00000001407CA6A0_Value
{
    long long nFirst;                                // +0x00
    long long nSecond;                               // +0x08

    sub_00000001407CA6A0_Value(const sub_00000001407CA6A0_Value& tOther) = default;
    sub_00000001407CA6A0_Value() {}
};

struct sub_00000001407CA6A0_Object
{
    void* pUnknown;                                  // +0x00
    sub_00000001407CA6A0_Value tValue;               // +0x08
};

void sub_00000001407C9600(sub_00000001407CA6A0_Value* pValue, int nId, void* pArg);   // 0x00000001407C9600

// 0x00000001407CA6A0
void sub_00000001407CA6A0(sub_00000001407CA6A0_Object* pObject, const int* pId, void** ppArg)
{
    sub_00000001407CA6A0_Value tValue = pObject->tValue;
    sub_00000001407C9600(&tValue, *pId, *ppArg);
}
