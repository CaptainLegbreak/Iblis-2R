// Sets the object's name id from its name string (or "Master" when it has none or it is empty), then calls its refresh slot.
struct Name_140F9CFF0
{
    int nId;
};

struct String_140F9CFF0
{
    char aUnk00[0x10];
    union
    {
        int nFlags;                         // 0x10, sign bit: heap
        struct
        {
            unsigned int nLength : 30;      // 0x10, low 30 bits
            unsigned int nKind : 2;
        };
    };
    char aUnk14[0x0C];
    char aInline[8];                        // 0x20, or the heap pointer

    const char* Data() const { return nFlags >= 0 ? aInline : *(char* const*)aInline; }
};

struct Object_140F9CFF0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Refresh();                 // 0x90

    char aUnk008[0x140];
    String_140F9CFF0* pName;                // 0x148
    char aUnk150[0x04];
    Name_140F9CFF0 tName;                   // 0x154
};

void sub_00000001407E6720(Name_140F9CFF0* pName, const char* pText, int nLength);   // 0x00000001407E6720
// iblis: differs here the result is a 4-byte name id, not a string

// 0x0000000140F9CFF0
bool sub_0000000140F9CFF0(Object_140F9CFF0* pObject)
{
    String_140F9CFF0* pString = pObject->pName;
    const char* pText;
    if (pString && (pText = pString->Data()) != 0 && *pText)
    {
        Name_140F9CFF0 tName;
        sub_00000001407E6720(&tName, pString->Data(), pString->nLength);
        pObject->tName = tName;
    }
    else
    {
        sub_00000001407E6720(&pObject->tName, "Master", 0);
    }
    pObject->Refresh();
    return true;
}
