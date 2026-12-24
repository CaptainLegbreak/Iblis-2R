// Replaces an object's eleven handlers, held from 0x18 on, by the ones of a set.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pTo, Storage_14006E5A0* pFrom);   // 0x000000014006E5A0
unsigned long long* sub_00000001407659D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001407659D0

struct Handler_140C8E130
{
    virtual void Destroy(int nFlags);
};
// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_140BFD7B0
{
    unsigned long long aWords[5];           // 0x00

    __forceinline void Assign(Function_140BFD7B0& tOther)
    {
        if (&tOther != this)
        {
            Handler_140C8E130* p = (*(const unsigned char*)aWords & 1) ? (Handler_140C8E130*)(aWords[0] & ~1ULL) : (Handler_140C8E130*)this;
            if (p)
            {
                p->Destroy(0);
                sub_000000014005EF70((Tagged14005F1C0*)this);
            }
            sub_000000014006E5A0((Storage_14006E5A0*)this, (Storage_14006E5A0*)&tOther);
        }
    }
};
struct Handlers_140BFD7B0
{
    Function_140BFD7B0 t00;                 // 0x000
    Function_140BFD7B0 t28;                 // 0x028
    Function_140BFD7B0 t50;                 // 0x050
    Function_140BFD7B0 t78;                 // 0x078
    Function_140BFD7B0 tA0;                 // 0x0A0
    Function_140BFD7B0 tC8;                 // 0x0C8
    Function_140BFD7B0 tF0;                 // 0x0F0
    Function_140BFD7B0 t118;                // 0x118
    Function_140BFD7B0 t140;                // 0x140
    Function_140BFD7B0 t168;                // 0x168
    Function_140BFD7B0 t190;                // 0x190
};
struct Object_140BFD7B0
{
    char unk0x00[0x18];
    Handlers_140BFD7B0 tHandlers;           // 0x18
};

// 0x0000000140BFD7B0
void sub_0000000140BFD7B0(Object_140BFD7B0* pObject, Handlers_140BFD7B0* pNew)
{
    sub_00000001407659D0(pObject->tHandlers.t00.aWords, pNew->t00.aWords);
    sub_00000001407659D0(pObject->tHandlers.t28.aWords, pNew->t28.aWords);
    sub_00000001407659D0(pObject->tHandlers.t50.aWords, pNew->t50.aWords);
    sub_00000001407659D0(pObject->tHandlers.t78.aWords, pNew->t78.aWords);
    pObject->tHandlers.tA0.Assign(pNew->tA0);
    sub_00000001407659D0(pObject->tHandlers.tC8.aWords, pNew->tC8.aWords);
    pObject->tHandlers.tF0.Assign(pNew->tF0);
    sub_00000001407659D0(pObject->tHandlers.t118.aWords, pNew->t118.aWords);
    pObject->tHandlers.t140.Assign(pNew->t140);
    pObject->tHandlers.t168.Assign(pNew->t168);
    sub_00000001407659D0(pObject->tHandlers.t190.aWords, pNew->t190.aWords);
}
