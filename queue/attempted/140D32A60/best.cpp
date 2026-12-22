struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_140BC5040
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
    char aBuffer[0x10];         // 0x18

    ~String_140BC5040()
    {
        if ((nCapacity & 0x8000000000000000LL) == 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
String_140BC5040 sub_0000000140BC5040(int nValue);   // 0x0000000140BC5040

// The text of a string and its length.
struct StringView_140D32A60
{
    const char* pData;
    unsigned long long nSize;
};

struct Screen_1406C5B80
{
    char unk0x0000[0x3598];
    int nCurrent;                           // 0x3598
};
void sub_00000001406C6170(Screen_1406C5B80* pScreen, int nMode);   // 0x00000001406C6170

struct Object_1406C60D0;
int sub_00000001406C60D0(Object_1406C60D0* pScreen, const StringView_140D32A60* pText);   // 0x00000001406C60D0
// iblis: differs the callee reads only the text and the length of its string, passed here as a view

struct Owner_140D32A60
{
    char unk0x000[0x180];
    Screen_1406C5B80** ppScreen;            // 0x180
};

// Switches the screen to the entry named by the number nValue; false when there is no such entry or it is
// already the current one.
// 0x0000000140D32A60
bool sub_0000000140D32A60(Owner_140D32A60* pThis, unsigned char nValue)
{
    Screen_1406C5B80** ppScreen = pThis->ppScreen;
    Screen_1406C5B80* pScreen = *ppScreen;
    int nIndex;
    {
        const String_140BC5040& tName = sub_0000000140BC5040(nValue);
        StringView_140D32A60 tView = { tName.pData, tName.nSize };
        nIndex = sub_00000001406C60D0((Object_1406C60D0*)pScreen, &tView);
    }
    if (nIndex >= 0 && nIndex != (*ppScreen)->nCurrent)
    {
        sub_00000001406C6170(*ppScreen, nIndex);
        return true;
    }
    return false;
}
