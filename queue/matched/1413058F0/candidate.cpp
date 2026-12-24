// Writes each entry's key and value into a new writer node of the object's list at +0x40.
struct Writer_1414638A0;

void sub_00000001412D5900(Writer_1414638A0* pWriter, const char* szKey);   // 0x00000001412D5900
void sub_00000001412DF300(Writer_1414638A0* pWriter, const char* szValue);   // 0x00000001412DF300

struct Entry_1413058F0
{
    virtual void Slot0() = 0;
    virtual const char* GetKey() = 0;
    virtual const char* GetValue() = 0;
};

struct List_1413058F0
{
    Writer_1414638A0* Add();   // 0x0000000141305980
};

struct Object_1413058F0
{
    char pad00[0x40];
    List_1413058F0 tList;   // 0x40
};

// 0x00000001413058F0
void sub_00000001413058F0(Object_1413058F0* pThis, Entry_1413058F0** ppEntries, unsigned long long nCount)
{
    for (unsigned long long i = 0; i < nCount; ++i)
    {
        Writer_1414638A0* pWriter = pThis->tList.Add();
        sub_00000001412D5900(pWriter, ppEntries[i]->GetKey());
        sub_00000001412DF300(pWriter, ppEntries[i]->GetValue());
    }
}
