struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};

struct sub_0000000140069E80_Slot
{
    unsigned long long nTagged;             // 0x00
};

struct Member_00000001415BD600;

void sub_000000014005F1C0(sub_0000000140069E80_Slot* pSlot);   // 0x000000014005F1C0
void sub_0000000140843FB0(Member_00000001415BD600* pMember);   // 0x0000000140843FB0
void sub_00000001409A4E20(Member_00000001415BD600* pMember);   // 0x00000001409A4E20

extern sub_0000000140069E80_Slot g_0000000141D14F10;   // 0x0000000141D14F10
extern Member_00000001415BD600 g_0000000141D14E58;   // 0x0000000141D14E58
extern Member_00000001415BD600 g_0000000141D13400;   // 0x0000000141D13400

// 0x00000001415BD600
void sub_00000001415BD600()
{
    sub_0000000140069E80_Object* pObject;
    if (*(unsigned char*)&g_0000000141D14F10 & 1)
    {
        pObject = (sub_0000000140069E80_Object*)(g_0000000141D14F10.nTagged & ~1ull);
        if (!pObject)
            goto Members;
    }
    else
    {
        pObject = (sub_0000000140069E80_Object*)&g_0000000141D14F10;
    }
    pObject->Destroy(0);
    sub_000000014005F1C0(&g_0000000141D14F10);
Members:
    sub_0000000140843FB0(&g_0000000141D14E58);
    sub_00000001409A4E20(&g_0000000141D13400);
}
