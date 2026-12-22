// iblis: std:c++17
struct Resource_140A2F2A0;
struct Local_30_140A30810
{
    long long n00;
    int n08;
};
struct Object1_140A30810
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73(long long *, int, long long *);
};
void sub_0000000140A1EA30(void *, Resource_140A2F2A0 *);   // 0x0000000140A1EA30

// Lifted from the image's own code with Ghidra's decompiler, its shape then found by search: names and types are inferred.
// 0x0000000140A30810
void sub_0000000140A30810(long long pObject, long long pArg2, unsigned int nArg3, long long pArg4, unsigned int nArg5)
{
    Local_30_140A30810 tLocal1;
    void* pValue1;
    long long nValue1;

    tLocal1.n00 = (unsigned long long)nArg5 + *(long long *)(pArg4 + 0x10);
    nValue1 = (nArg3 & 0xffffffff) + *(long long *)(pArg2 + 0x10);
    tLocal1.n08 = 0;
    ((Object1_140A30810 *)(*(long long **)(pObject + 0x60)))->Slot73(&tLocal1.n00, 1, &nValue1);
    pValue1 = *(void **)(pArg2 + 0x60);
    if (pValue1 != nullptr && *(long long *)((long long)pValue1 + 8) != 0)
    {
        sub_0000000140A1EA30(*(void **)(pObject + 0x38), (Resource_140A2F2A0 *)pValue1);
    }
    pValue1 = *(void **)(pArg4 + 0x60);
    if (pValue1 != nullptr && *(long long *)((long long)pValue1 + 8) != 0)
    {
        sub_0000000140A1EA30(*(void **)(pObject + 0x38), (Resource_140A2F2A0 *)pValue1);
    }
}
