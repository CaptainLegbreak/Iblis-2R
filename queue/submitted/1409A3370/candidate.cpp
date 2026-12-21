// The destructor of the object 0x1415BD600 tears down at exit (its global instance at 0x141D13400): the
// small-buffer holder at +0x1B10 (object destroyed in place or on the heap, then its storage released), the member
// at +0x1A58, then the base part (tail call).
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
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_00000001409A4E20(Member_00000001415BD600* pMember);   // 0x00000001409A4E20
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x00000001409A3370
void sub_00000001409A3370(Member_00000001415BD600* pThis)
{
    sub_0000000140069E80_Slot* pSlot = (sub_0000000140069E80_Slot*)((char*)pThis + 0x1B10);
    sub_0000000140069E80_Object* pObject = (*(unsigned char*)pSlot & 1)
        ? (sub_0000000140069E80_Object*)(pSlot->nTagged & ~1ull)
        : (sub_0000000140069E80_Object*)pSlot;
    if (pObject)
    {
        pObject->Destroy(0);
        sub_000000014005F1C0(pSlot);
    }
    sub_0000000140843FB0((Member_00000001415BD600*)((char*)pThis + 0x1A58));
    sub_00000001409A4E20(pThis);
}
