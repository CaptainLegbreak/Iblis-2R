// Under the object's lock, says whether its table holds an entry for the key.
struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Table_00000001414DEDB0
{
    char unk0x00[0x10];
};

void* sub_00000001414DF7F0(Table_00000001414DEDB0* pTable, void** pKey);   // 0x00000001414DF7F0

struct LockedTable_00000001414DEDB0
{
    void* pUnk0x00;
    CRITICAL_SECTION tLock;   // 0x08
    char unk0x30[0x08];
    Table_00000001414DEDB0 tTable;   // 0x38
};

// 0x00000001414DEDB0
bool sub_00000001414DEDB0(LockedTable_00000001414DEDB0* pThis, void* pKey)
{
    EnterCriticalSection(&pThis->tLock);
    bool bFound = sub_00000001414DF7F0(&pThis->tTable, &pKey) != 0;
    LeaveCriticalSection(&pThis->tLock);
    return bFound;
}
