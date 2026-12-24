// The destructor of the object 0x14152EE60 tears down at exit (its global instance at 0x141C24230): the
// small-buffer holder at +0x1B10 (object destroyed in place or on the heap, then its storage released), the member
// at +0x1A58, then the base part (tail call).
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
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_00000001409321E0(Member_000000014152EE60* pMember);   // 0x00000001409321E0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140930730
void sub_0000000140930730(Member_000000014152EE60* pThis)
{
    sub_0000000140064930_Slot* pSlot = (sub_0000000140064930_Slot*)((char*)pThis + 0x1B10);
    sub_0000000140064930_Object* pObject = (*(unsigned char*)pSlot & 1)
        ? (sub_0000000140064930_Object*)(pSlot->nTagged & ~1ull)
        : (sub_0000000140064930_Object*)pSlot;
    if (pObject)
    {
        pObject->Destroy(0);
        sub_000000014005EF70(pSlot);
    }
    sub_00000001407D2E40((Member_000000014152EE60*)((char*)pThis + 0x1A58));
    sub_00000001409321E0(pThis);
}
