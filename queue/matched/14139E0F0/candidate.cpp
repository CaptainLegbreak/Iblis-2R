// The other direction of the verified 0x14139EDA0: walks a message's fields through its descriptor and hands each
// repeated field, and each set singular field, to its writer.
struct Field_14139E0F0
{
    char unk0x00[0x30];
    int nLabel;                                  // 0x30, 3 = repeated
    char unk0x34[0x88 - 0x34];
};

struct Descriptor_14139E0F0
{
    char unk0x00[0x2C];
    int nFieldCount;                             // 0x2C
    Field_14139E0F0* pFields;                    // 0x30
};

// 16 bytes, returned through a caller temp; the second word is not read here.
struct Metadata_14139E0F0
{
    Descriptor_14139E0F0* pDescriptor;
    void* pExtra;
};

struct Message_14139E0F0;

struct Reflection_14139E0F0
{
    virtual void v00() = 0; virtual void v08() = 0; virtual void v10() = 0; virtual void v18() = 0;
    virtual bool HasField(const Message_14139E0F0* pMessage, const Field_14139E0F0* pField) = 0;   // +0x20
};

struct Message_14139E0F0
{
    virtual void v00() = 0; virtual void v08() = 0; virtual void v10() = 0; virtual void v18() = 0;
    virtual void v20() = 0; virtual void v28() = 0; virtual void v30() = 0; virtual void v38() = 0;
    virtual void v40() = 0; virtual void v48() = 0; virtual void v50() = 0; virtual void v58() = 0;
    virtual void v60() = 0; virtual void v68() = 0; virtual void v70() = 0; virtual void v78() = 0;
    virtual void v80() = 0;
    virtual Reflection_14139E0F0* GetReflection() = 0;    // +0x88
    virtual Metadata_14139E0F0 GetMetadata() = 0;          // +0x90
};

struct Value_14139E0F0;
void sub_000000014139D720(Message_14139E0F0* pMessage, Reflection_14139E0F0* pReflection, Field_14139E0F0* pField, Value_14139E0F0* pOut, bool bFlag);   // 0x000000014139D720
void sub_000000014139DCC0(Message_14139E0F0* pMessage, Reflection_14139E0F0* pReflection, Field_14139E0F0* pField, Value_14139E0F0* pOut, bool bFlag);   // 0x000000014139DCC0

// 0x000000014139E0F0
void sub_000000014139E0F0(Message_14139E0F0* pMessage, Value_14139E0F0* pOut, bool bFlag)
{
    Reflection_14139E0F0* pReflection = pMessage->GetReflection();
    Descriptor_14139E0F0* pDescriptor = pMessage->GetMetadata().pDescriptor;
    for (int i = 0; i < pDescriptor->nFieldCount; ++i)
    {
        Field_14139E0F0* pField = &pDescriptor->pFields[i];
        if (pField->nLabel == 3)
            sub_000000014139D720(pMessage, pReflection, pField, pOut, bFlag);
        else if (pReflection->HasField(pMessage, pField))
            sub_000000014139DCC0(pMessage, pReflection, pField, pOut, bFlag);
    }
}
