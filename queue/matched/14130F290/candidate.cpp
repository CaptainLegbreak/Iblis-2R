// The other direction of the verified 0x14130FF40: walks a message's fields through its descriptor and hands each
// repeated field, and each set singular field, to its writer.
struct Field_14130F290
{
    char unk0x00[0x30];
    int nLabel;                                  // 0x30, 3 = repeated
    char unk0x34[0x88 - 0x34];
};

struct Descriptor_14130F290
{
    char unk0x00[0x2C];
    int nFieldCount;                             // 0x2C
    Field_14130F290* pFields;                    // 0x30
};

// 16 bytes, returned through a caller temp; the second word is not read here.
struct Metadata_14130F290
{
    Descriptor_14130F290* pDescriptor;
    void* pExtra;
};

struct Message_14130F290;

struct Reflection_14130F290
{
    virtual void v00() = 0; virtual void v08() = 0; virtual void v10() = 0; virtual void v18() = 0;
    virtual bool HasField(const Message_14130F290* pMessage, const Field_14130F290* pField) = 0;   // +0x20
};

struct Message_14130F290
{
    virtual void v00() = 0; virtual void v08() = 0; virtual void v10() = 0; virtual void v18() = 0;
    virtual void v20() = 0; virtual void v28() = 0; virtual void v30() = 0; virtual void v38() = 0;
    virtual void v40() = 0; virtual void v48() = 0; virtual void v50() = 0; virtual void v58() = 0;
    virtual void v60() = 0; virtual void v68() = 0; virtual void v70() = 0; virtual void v78() = 0;
    virtual void v80() = 0;
    virtual Reflection_14130F290* GetReflection() = 0;    // +0x88
    virtual Metadata_14130F290 GetMetadata() = 0;          // +0x90
};

struct Value_14130F290;
void sub_000000014130E8C0(Message_14130F290* pMessage, Reflection_14130F290* pReflection, Field_14130F290* pField, Value_14130F290* pOut, bool bFlag);   // 0x000000014130E8C0
void sub_000000014130EE60(Message_14130F290* pMessage, Reflection_14130F290* pReflection, Field_14130F290* pField, Value_14130F290* pOut, bool bFlag);   // 0x000000014130EE60

// 0x000000014130F290
void sub_000000014130F290(Message_14130F290* pMessage, Value_14130F290* pOut, bool bFlag)
{
    Reflection_14130F290* pReflection = pMessage->GetReflection();
    Descriptor_14130F290* pDescriptor = pMessage->GetMetadata().pDescriptor;
    for (int i = 0; i < pDescriptor->nFieldCount; ++i)
    {
        Field_14130F290* pField = &pDescriptor->pFields[i];
        if (pField->nLabel == 3)
            sub_000000014130E8C0(pMessage, pReflection, pField, pOut, bFlag);
        else if (pReflection->HasField(pMessage, pField))
            sub_000000014130EE60(pMessage, pReflection, pField, pOut, bFlag);
    }
}
