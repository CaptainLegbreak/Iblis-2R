// 0x00000001410E3410  runs three steps on an object

struct sub_00000001410E3410_Object
{
    char pad00[0x10];
    int nValue;     // 0x10
};

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C

void sub_00000001410E2ED0(sub_00000001410E3410_Object* pObject, int nArg2, int nArg3, int nArg4);   // 0x00000001410E2ED0
void sub_00000001410E3310(sub_00000001410E3410_Object* pObject);   // 0x00000001410E3310
void sub_00000001410E3390(sub_00000001410E3410_Object* pObject);   // 0x00000001410E3390

// 0x00000001410E3410
void sub_00000001410E3410(sub_00000001410E3410_Object* pObject)
{
    sub_00000001410E2ED0(pObject, 0, pObject->nValue, g_0000000141F64F2C);
    sub_00000001410E3310(pObject);
    sub_00000001410E3390(pObject);
}
