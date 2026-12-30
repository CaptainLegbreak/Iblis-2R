// iblis: std:c++17
extern void* g_00000001416534F8[];   // 0x00000001416534F8
extern void* g_0000000141653560[];   // 0x0000000141653560
extern long long g_0000000141C2D680;   // 0x0000000141C2D680

// The engine's string with its 16-byte local buffer.
struct String_1400357E0
{
    char* pData;                       // 0x00
    unsigned long long nSize;          // 0x08
    unsigned long long nCapacity;      // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                  // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; pData[0] = 0; }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// Storage of a type-erased callable: the object itself, or a pointer to it with the low bit set.
struct Storage_14006E5A0
{
    unsigned long long aWords[5];
};
Storage_14006E5A0* sub_00000001404A1050(Storage_14006E5A0* pTo, const Storage_14006E5A0* pFrom);   // 0x00000001404A1050

struct TextField_1406154F0;

// A callable that calls back into the text field: a vtable and the field.
struct Callback_1406154F0
{
    const void* pVtable;
    TextField_1406154F0* pField;
};
struct Callable_1406154F0 : Storage_14006E5A0
{
    Callable_1406154F0() { aWords[0] = 1; }
    void Set(const void* pVtable, TextField_1406154F0* pField) { Callback_1406154F0* p = (Callback_1406154F0*)this; p->pVtable = pVtable; p->pField = pField; }
};

struct Object_140615610;
void sub_0000000140615610(Object_140615610* pSettings);   // 0x0000000140615610

// The settings of a text input session (0x108 bytes).
struct Object_140615610
{
    long long nId = -1;                     // 0x00
    int nKind = 0;                         // 0x08
    String_1400357E0 tText;            // 0x10
    String_1400357E0 tTitle;           // 0x38
    String_1400357E0 tHint;            // 0x60
    int nField88 = 0;                  // 0x88
    int nLimit = 0;                        // 0x8C
    Callable_1406154F0 tOnText;        // 0x90
    Callable_1406154F0 tOnDone;        // 0xB8
    Callable_1406154F0 tFilter;        // 0xE0
    ~Object_140615610() { sub_0000000140615610(this); }
};
struct Record_140B45C90;
void sub_0000000140B458D0(const Record_140B45C90* pSettings);   // 0x0000000140B458D0

struct TextField_1406154F0
{
    char aPad000[0x558];
    const char* pText;                 // 0x558
    unsigned long long nTextSize;      // 0x560
    char aPad568[0x24];
    int nKind;                         // 0x58C
    char aPad590[0x1F0];
    int nLimit;                        // 0x780
    char aPad784[0x274];
    Storage_14006E5A0 tFilter;         // 0x9F8
};

// Opens a text input session for the field, with its text, its length limit and its callbacks.
// 0x00000001406154F0
void sub_00000001406154F0(TextField_1406154F0* pField)
{
    Object_140615610 tSettings;
    tSettings.nId = g_0000000141C2D680;
    tSettings.nKind = pField->nKind;
    tSettings.nLimit = pField->nLimit;
    tSettings.tOnText.Set(g_00000001416534F8, pField);
    tSettings.tOnDone.Set(g_0000000141653560, pField);
    sub_00000001404A1050(&tSettings.tFilter, &pField->tFilter);
    tSettings.tText.assign(pField->pText, pField->nTextSize);
    sub_0000000140B458D0((const Record_140B45C90*)&tSettings);
}
