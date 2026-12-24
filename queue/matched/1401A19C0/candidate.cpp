struct Object_1401A19C0
{
    char pad_0000[0x21];            // 0x00
    bool bActive;                   // 0x21
};

extern int g_0000000141DEBBA8;     // 0x0000000141DEBBA8
extern float g_0000000141DEBBB0;   // 0x0000000141DEBBB0

void sub_00000001401A1730(Object_1401A19C0* pObject);   // 0x00000001401A1730
// iblis: differs it takes the object in rcx; the units disagree on its parameter type
void sub_00000001401A1600();   // 0x00000001401A1600

// 0x00000001401A19C0
void sub_00000001401A19C0(Object_1401A19C0* pObject)
{
    if (g_0000000141DEBBA8 == 8 || g_0000000141DEBBA8 == 9)
    {
        g_0000000141DEBBA8 = 7;
        g_0000000141DEBBB0 = 0.0f;
    }
    if (pObject->bActive)
    {
        sub_00000001401A1730(pObject);
        pObject->bActive = false;
    }
    else
    {
        sub_00000001401A1600();
        sub_00000001401A1730(pObject);
    }
}
