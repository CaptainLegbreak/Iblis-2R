struct sub_000000014152AE60_Value
{
    virtual ~sub_000000014152AE60_Value();
};

struct sub_000000014152AE60_Global
{
    unsigned char aUnknown00[0x88];
    unsigned char aList[0x18];
    unsigned char aValue[0x40];
    bool bHasValue;
};

extern sub_000000014152AE60_Global g_0000000141F75300;   // 0x0000000141F75300
struct Array_14066C260;
void sub_000000014066C260(Array_14066C260* pThis);   // 0x000000014066C260
struct Object_14066B430;
void sub_000000014066B430(Object_14066B430* pObject);   // 0x000000014066B430

// 0x000000014152AE60
void sub_000000014152AE60()
{
    if (g_0000000141F75300.bHasValue)
    {
        reinterpret_cast<sub_000000014152AE60_Value*>(g_0000000141F75300.aValue)->~sub_000000014152AE60_Value();
    }
    g_0000000141F75300.bHasValue = false;
    sub_000000014066C260((Array_14066C260*)g_0000000141F75300.aList);
    sub_000000014066B430((Object_14066B430*)&g_0000000141F75300);
}
