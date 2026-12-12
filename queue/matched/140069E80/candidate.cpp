// Destroys the object a tagged slot holds: with bit 0 set the slot holds a heap pointer (tag cleared), otherwise the
// object lives in the slot itself. Then hands the slot to sub_000000014005F1C0.
struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};

struct sub_0000000140069E80_Slot
{
    unsigned long long nTagged;             // 0x00
};

void sub_000000014005F1C0(sub_0000000140069E80_Slot* pSlot);   // 0x000000014005F1C0

// 0x0000000140069E80
void sub_0000000140069E80(sub_0000000140069E80_Slot* pSlot)
{
    sub_0000000140069E80_Object* pObject;
    if (*(unsigned char*)pSlot & 1)   // the tag is tested on the low byte (test byte ptr), then the whole slot is read
    {
        pObject = (sub_0000000140069E80_Object*)(pSlot->nTagged & ~1ull);
        if (!pObject)
        {
            return;
        }
    }
    else
    {
        pObject = (sub_0000000140069E80_Object*)pSlot;
    }
    pObject->Destroy(0);
    sub_000000014005F1C0(pSlot);
}
