// Replaces the object cached at 0x142A96CB8: releases the old one (0x14019F9A0) and creates a new one from the
// first member of the given object.

void sub_000000014019F9A0(void* pObject);   // 0x000000014019F9A0
void* sub_00000001401A0C00(void* pSource, int nArg1, int nArg2, int nArg3);   // 0x00000001401A0C00
extern void* g_0000000142A96CB8;   // 0x0000000142A96CB8

struct sub_00000001401FDD20_Object
{
    void* pSource;                                     // +0x00
};

// 0x00000001401FDD20
void sub_00000001401FDD20(sub_00000001401FDD20_Object* pObject)
{
    if (g_0000000142A96CB8)
    {
        sub_000000014019F9A0(g_0000000142A96CB8);
        g_0000000142A96CB8 = nullptr;
    }
    g_0000000142A96CB8 = sub_00000001401A0C00(pObject->pSource, 0, 0, 1);
}
