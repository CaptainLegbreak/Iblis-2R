struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
};

struct sub_0000000140064930_Slot
{
    unsigned long long nTagged;             // 0x00
};

struct Member_000000014152EE60;

void sub_000000014005EF70(sub_0000000140064930_Slot* pSlot);   // 0x000000014005EF70
void sub_00000001407D2E40(Member_000000014152EE60* pMember);   // 0x00000001407D2E40
void sub_00000001409321E0(Member_000000014152EE60* pMember);   // 0x00000001409321E0

extern sub_0000000140064930_Slot g_0000000141C25D40;   // 0x0000000141C25D40
extern Member_000000014152EE60 g_0000000141C25C88;   // 0x0000000141C25C88
extern Member_000000014152EE60 g_0000000141C24230;   // 0x0000000141C24230

// 0x000000014152EE60
void sub_000000014152EE60()
{
    sub_0000000140064930_Object* pObject;
    if (*(unsigned char*)&g_0000000141C25D40 & 1)
    {
        pObject = (sub_0000000140064930_Object*)(g_0000000141C25D40.nTagged & ~1ull);
        if (!pObject)
            goto Members;
    }
    else
    {
        pObject = (sub_0000000140064930_Object*)&g_0000000141C25D40;
    }
    pObject->Destroy(0);
    sub_000000014005EF70(&g_0000000141C25D40);
Members:
    sub_00000001407D2E40(&g_0000000141C25C88);
    sub_00000001409321E0(&g_0000000141C24230);
}
