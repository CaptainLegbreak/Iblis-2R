// D2R-only: forwards to the virtual at +0x88 of the object at +0x20, returning its result by value. Written from
// the disassembly.

struct Unk_14108C820_Result
{
    void* pFirst;    // +0x00
    void* pSecond;   // +0x08

    // a non-trivial copy: the result is built straight into the caller's return slot
    Unk_14108C820_Result(const Unk_14108C820_Result& tOther);
};

struct Unk_14108C820_Target
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16();
    virtual Unk_14108C820_Result V17(void* a, void* b, void* c);   // +0x88
};

struct Unk_14108C820
{
    char _unk0x00[0x20];
    Unk_14108C820_Target* pTarget;                   // +0x20

    Unk_14108C820_Result sub_000000014108C820(void* a, void* b, void* c);
};

// 0x000000014108C820
Unk_14108C820_Result Unk_14108C820::sub_000000014108C820(void* a, void* b, void* c)
{
    return pTarget->V17(a, b, c);
}
