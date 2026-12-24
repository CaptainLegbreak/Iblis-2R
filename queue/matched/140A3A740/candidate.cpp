struct Entry_140A3A740
{
    void* pObject;          // 0x00
    int nIndex;             // 0x08
};

class Table_140A3A740
{
public:
    Entry_140A3A740 sub_0000000140A3AF40(void* pKey);   // 0x0000000140A3AF40
};

bool sub_0000000140A04120(void* pObject, int nIndex, void* pArg);   // 0x0000000140A04120

class Owner_140A3A740
{
public:
    void* pVtbl;            // 0x00
    Table_140A3A740 table;  // 0x08

    bool sub_0000000140A3A740(void* pKey, void* pArg);
};

// Looks the key up in the table and forwards the found entry.
// 0x0000000140A3A740
bool Owner_140A3A740::sub_0000000140A3A740(void* pKey, void* pArg)
{
    alignas(16) Entry_140A3A740 entry;
    entry = table.sub_0000000140A3AF40(pKey);
    if (entry.pObject == nullptr)
        return false;
    return sub_0000000140A04120(entry.pObject, entry.nIndex, pArg);
}
