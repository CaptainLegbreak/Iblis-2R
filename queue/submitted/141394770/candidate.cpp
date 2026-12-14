// Writes each entry's key and value into a new writer node of the object's list at +0x40.
struct Writer_1414F1ED0;

void sub_000000014136DF90(Writer_1414F1ED0* pWriter, const char* szKey);   // 0x000000014136DF90
void sub_000000014136E050(Writer_1414F1ED0* pWriter, const char* szValue);   // 0x000000014136E050

struct Entry_141394770
{
    virtual void Slot0() = 0;
    virtual const char* GetKey() = 0;
    virtual const char* GetValue() = 0;
};

struct List_141394770
{
    Writer_1414F1ED0* Add();   // 0x0000000141394800
};

struct Object_141394770
{
    char pad00[0x40];
    List_141394770 tList;   // 0x40
};

// 0x0000000141394770
void sub_0000000141394770(Object_141394770* pThis, Entry_141394770** ppEntries, unsigned long long nCount)
{
    for (unsigned long long i = 0; i < nCount; ++i)
    {
        Writer_1414F1ED0* pWriter = pThis->tList.Add();
        sub_000000014136DF90(pWriter, ppEntries[i]->GetKey());
        sub_000000014136E050(pWriter, ppEntries[i]->GetValue());
    }
}
