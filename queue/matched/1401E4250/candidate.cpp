struct Object_1401E4250
{
    char pad_0000[0x21];            // 0x00
    bool bActive;                   // 0x21
};

extern int g_00000001419E95C0;     // 0x00000001419E95C0
extern float g_00000001419E95C8;   // 0x00000001419E95C8

void sub_00000001401E3FC0(Object_1401E4250* pObject);   // 0x00000001401E3FC0
// iblis: differs it takes the object in rcx; the units disagree on its parameter type
void sub_00000001401E3E90();   // 0x00000001401E3E90

// 0x00000001401E4250
void sub_00000001401E4250(Object_1401E4250* pObject)
{
    if (g_00000001419E95C0 == 8 || g_00000001419E95C0 == 9)
    {
        g_00000001419E95C0 = 7;
        g_00000001419E95C8 = 0.0f;
    }
    if (pObject->bActive)
    {
        sub_00000001401E3FC0(pObject);
        pObject->bActive = false;
    }
    else
    {
        sub_00000001401E3E90();
        sub_00000001401E3FC0(pObject);
    }
}
