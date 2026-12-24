extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

int sub_00000001401F4660(void* pUnused, const char* szText, char* szOut);   // 0x00000001401F4660
unsigned int sub_0000000140B577D0(const char* szString);   // 0x0000000140B577D0
// iblis: differs the hash its tail call leaves in eax is stored here; the recorded definition ignores that result
char* sub_0000000140B572E0(const char* szString);   // 0x0000000140B572E0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_1401F3AE0
{
    unsigned int nHash;                     // 0x00
    char aUnk04[0x28 - 0x04];
    char* szName;                           // 0x28
};
struct Entry_1401F4220;
Entry_1401F4220* sub_00000001401F48F0(void* pTable, void* pKey);   // 0x00000001401F48F0
struct HashTable
{
    char aUnk00[8];
    void* sub_00000001401F5780(unsigned int nHash);   // 0x00000001401F5780
};

struct Registry_1401F3AE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual int IsReady();
    HashTable tTable;                       // 0x08

    void Added(char* szKey);   // 0x00000001401F4510
    int Add(const char* szName);
};

// Adds a name to the registry under its key (the text after a '*', or before it): a new key gets a table entry
// holding its hash and a copy of the key, and the registry is told. 0 for an empty name, a registry that is not
// ready or an empty key.
// 0x00000001401F3AE0
int Registry_1401F3AE0::Add(const char* szName)
{
    int nResult = 0;
    if (szName && *szName && IsReady())
    {
        char szKey[0x100];
        memset(szKey, 0, sizeof(szKey));
        // the callee never reads its first argument and the image doesn't set it: what was passed isn't known
        sub_00000001401F4660(nullptr, szName, szKey);
        if (szKey[0])
        {
            nResult = 1;
            if (!sub_00000001401F48F0(&tTable, szKey))
            {
                unsigned int nHash = sub_0000000140B577D0(szKey);
                Entry_1401F3AE0* pEntry = static_cast<Entry_1401F3AE0*>(tTable.sub_00000001401F5780(nHash));
                pEntry->nHash = nHash;
                if (pEntry->szName != szKey)
                {
                    sub_0000000140B3AC60()->Free(pEntry->szName);
                    pEntry->szName = sub_0000000140B572E0(szKey);
                }
                Added(szKey);
            }
        }
    }
    return nResult;
}
