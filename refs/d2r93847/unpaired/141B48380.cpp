// For kind 2, copies the 16-byte value of the member at +0x678 (0x141B574E0, read under its lock) to *pValue and
// returns true; false for any other kind.

struct sub_0000000141B574E0_Value
{
    unsigned long long a;
    unsigned long long b;

    sub_0000000141B574E0_Value() {}
};

struct sub_0000000141B574E0_Object
{
    void* pLock;                                       // +0x00
    sub_0000000141B574E0_Value tValue;                 // +0x08

    sub_0000000141B574E0_Value sub_0000000141B574E0();   // 0x0000000141B574E0
};

struct sub_0000000141B48380_Object
{
    char _unk0x000[0x678];
    sub_0000000141B574E0_Object tMember678;          // +0x678
};

// 0x0000000141B48380
bool sub_0000000141B48380(sub_0000000141B48380_Object* pObject, int nKind, sub_0000000141B574E0_Value* pValue)
{
    if (nKind == 2)
    {
        *pValue = pObject->tMember678.sub_0000000141B574E0();
        return true;
    }

    return false;
}
