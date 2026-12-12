void* sub_0000000140667600(void* pOwner, const char* szName);   // 0x0000000140667600

struct Screen_00000001401EF8C0 { char pad0[0x1C0]; void* pAgeImage; void* pViolenceImage; };

// 0x00000001401EF8C0
void sub_00000001401EF8C0(Screen_00000001401EF8C0* pScreen)
{
    pScreen->pAgeImage = sub_0000000140667600(pScreen, "AgeDescriptorImage");
    pScreen->pViolenceImage = sub_0000000140667600(pScreen, "ViolenceDescriptorImage");
}
