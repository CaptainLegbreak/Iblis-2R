struct sub_00000001415B95D0_Value
{
    virtual ~sub_00000001415B95D0_Value();
};

struct sub_00000001415B95D0_Global
{
    unsigned char aUnknown00[0x88];
    unsigned char aList[0x18];
    unsigned char aValue[0x40];
    bool bHasValue;
};

extern sub_00000001415B95D0_Global g_00000001420648D0;   // 0x00000001420648D0
struct Array_1406DBE90;
void sub_00000001406DBE90(Array_1406DBE90* pThis);   // 0x00000001406DBE90
struct Object_1406DB060;
void sub_00000001406DB060(Object_1406DB060* pObject);   // 0x00000001406DB060

// 0x00000001415B95D0
void sub_00000001415B95D0()
{
    if (g_00000001420648D0.bHasValue)
    {
        reinterpret_cast<sub_00000001415B95D0_Value*>(g_00000001420648D0.aValue)->~sub_00000001415B95D0_Value();
    }
    g_00000001420648D0.bHasValue = false;
    sub_00000001406DBE90((Array_1406DBE90*)g_00000001420648D0.aList);
    sub_00000001406DB060((Object_1406DB060*)&g_00000001420648D0);
}
