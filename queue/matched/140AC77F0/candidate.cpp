struct sub_0000000140AC77F0_Object
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Reset();   // slot 25, +0xC8
    char aPad8[0x70];
    long long nLength;      // 0x78
    char aPad80[0x10];
    long long nPosition;    // 0x90

    sub_0000000140AC77F0_Object* SetPosition(long long nIndex, int* pStatus);
};

// 0x0000000140AC77F0
sub_0000000140AC77F0_Object* sub_0000000140AC77F0_Object::SetPosition(long long nIndex, int* pStatus)
{
    if (*pStatus > 0)
        return this;
    Reset();
    if (nIndex < 0 || nIndex > nLength)
    {
        *pStatus = 8;   // U_INDEX_OUTOFBOUNDS_ERROR
        return this;
    }
    nPosition = nIndex;
    return this;
}
