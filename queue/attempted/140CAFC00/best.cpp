struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_140B4AD00
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
    char aBuffer[0x10];         // 0x18

    ~String_140B4AD00()
    {
        if ((nCapacity & 0x8000000000000000LL) == 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
String_140B4AD00 sub_0000000140B4AD00(int nValue);   // 0x0000000140B4AD00

// The text of a string and its length.
struct StringView_140CAFC00
{
    const char* pData;
    unsigned long long nSize;
};

struct Screen_1406562A0
{
    char unk0x0000[0x3598];
    int nCurrent;                           // 0x3598
};
void sub_0000000140656890(Screen_1406562A0* pScreen, int nMode);   // 0x0000000140656890

struct Object_1406567F0;
int sub_00000001406567F0(Object_1406567F0* pScreen, const StringView_140CAFC00* pText);   // 0x00000001406567F0
// iblis: differs the callee reads only the text and the length of its string, passed here as a view

struct Owner_140CAFC00
{
    char unk0x000[0x180];
    Screen_1406562A0** ppScreen;            // 0x180
};

// Switches the screen to the entry named by the number nValue; false when there is no such entry or it is
// already the current one.
// 0x0000000140CAFC00
bool sub_0000000140CAFC00(Owner_140CAFC00* pThis, unsigned char nValue)
{
    Screen_1406562A0** ppScreen = pThis->ppScreen;
    Screen_1406562A0* pScreen = *ppScreen;
    int nIndex;
    {
        const String_140B4AD00& tName = sub_0000000140B4AD00(nValue);
        StringView_140CAFC00 tView = { tName.pData, tName.nSize };
        nIndex = sub_00000001406567F0((Object_1406567F0*)pScreen, &tView);
    }
    if (nIndex >= 0 && nIndex != (*ppScreen)->nCurrent)
    {
        sub_0000000140656890(*ppScreen, nIndex);
        return true;
    }
    return false;
}
