// The object's virtual at +0x10, or'ed with whether it is enabled (+0x48) and the kind is 1. Written from the
// disassembly.

struct sub_000000014140F780_Object
{
    virtual void Virtual00(); virtual void Virtual01();
    virtual bool Query();
    char _unk0x08[0x40];
    bool bEnabled;                                   // +0x48
};

// 0x000000014140F780
bool sub_000000014140F780(sub_000000014140F780_Object* pObject, int nKind)
{
    const bool bForced = pObject->bEnabled && nKind == 1;
    return pObject->Query() | bForced;
}
