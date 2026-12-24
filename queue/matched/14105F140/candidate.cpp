// 0x000000014105F140  runs three steps on an object

struct sub_000000014105F140_Object
{
    char pad00[0x10];
    int nValue;     // 0x10
};

extern int g_0000000141E75CBC;   // 0x0000000141E75CBC

void sub_000000014105EC00(sub_000000014105F140_Object* pObject, int nArg2, int nArg3, int nArg4);   // 0x000000014105EC00
void sub_000000014105F040(sub_000000014105F140_Object* pObject);   // 0x000000014105F040
void sub_000000014105F0C0(sub_000000014105F140_Object* pObject);   // 0x000000014105F0C0

// 0x000000014105F140
void sub_000000014105F140(sub_000000014105F140_Object* pObject)
{
    sub_000000014105EC00(pObject, 0, pObject->nValue, g_0000000141E75CBC);
    sub_000000014105F040(pObject);
    sub_000000014105F0C0(pObject);
}
