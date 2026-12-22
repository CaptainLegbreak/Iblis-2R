// Replaces an object's eleven handlers, held from 0x18 on, by the ones of a set.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pTo, Storage_1400781C0* pFrom);   // 0x00000001400781C0
unsigned long long* sub_00000001407D6AF0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001407D6AF0

struct Handler_140D10B40
{
    virtual void Destroy(int nFlags);
};
// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_140C78D40
{
    unsigned long long aWords[5];           // 0x00

    __forceinline void Assign(Function_140C78D40& tOther)
    {
        if (&tOther != this)
        {
            Handler_140D10B40* p = (*(const unsigned char*)aWords & 1) ? (Handler_140D10B40*)(aWords[0] & ~1ULL) : (Handler_140D10B40*)this;
            if (p)
            {
                p->Destroy(0);
                sub_000000014005F1C0((Tagged14005F1C0*)this);
            }
            sub_00000001400781C0((Storage_1400781C0*)this, (Storage_1400781C0*)&tOther);
        }
    }
};
struct Handlers_140C78D40
{
    Function_140C78D40 t00;                 // 0x000
    Function_140C78D40 t28;                 // 0x028
    Function_140C78D40 t50;                 // 0x050
    Function_140C78D40 t78;                 // 0x078
    Function_140C78D40 tA0;                 // 0x0A0
    Function_140C78D40 tC8;                 // 0x0C8
    Function_140C78D40 tF0;                 // 0x0F0
    Function_140C78D40 t118;                // 0x118
    Function_140C78D40 t140;                // 0x140
    Function_140C78D40 t168;                // 0x168
    Function_140C78D40 t190;                // 0x190
};
struct Object_140C78D40
{
    char unk0x00[0x18];
    Handlers_140C78D40 tHandlers;           // 0x18
};

// 0x0000000140C78D40
void sub_0000000140C78D40(Object_140C78D40* pObject, Handlers_140C78D40* pNew)
{
    sub_00000001407D6AF0(pObject->tHandlers.t00.aWords, pNew->t00.aWords);
    sub_00000001407D6AF0(pObject->tHandlers.t28.aWords, pNew->t28.aWords);
    sub_00000001407D6AF0(pObject->tHandlers.t50.aWords, pNew->t50.aWords);
    sub_00000001407D6AF0(pObject->tHandlers.t78.aWords, pNew->t78.aWords);
    pObject->tHandlers.tA0.Assign(pNew->tA0);
    sub_00000001407D6AF0(pObject->tHandlers.tC8.aWords, pNew->tC8.aWords);
    pObject->tHandlers.tF0.Assign(pNew->tF0);
    sub_00000001407D6AF0(pObject->tHandlers.t118.aWords, pNew->t118.aWords);
    pObject->tHandlers.t140.Assign(pNew->t140);
    pObject->tHandlers.t168.Assign(pNew->t168);
    sub_00000001407D6AF0(pObject->tHandlers.t190.aWords, pNew->t190.aWords);
}
