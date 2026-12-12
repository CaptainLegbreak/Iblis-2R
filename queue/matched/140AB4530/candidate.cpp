struct Entry_140AB4530
{
    void* pObject;          // 0x00
    int nIndex;             // 0x08
};

class Table_140AB4530
{
public:
    Entry_140AB4530 sub_0000000140AB4D30(void* pKey);   // 0x0000000140AB4D30
};

bool sub_0000000140A7DEB0(void* pObject, int nIndex, void* pArg);   // 0x0000000140A7DEB0

class Owner_140AB4530
{
public:
    void* pVtbl;            // 0x00
    Table_140AB4530 table;  // 0x08

    bool sub_0000000140AB4530(void* pKey, void* pArg);
};

// Looks the key up in the table and forwards the found entry.
// 0x0000000140AB4530
bool Owner_140AB4530::sub_0000000140AB4530(void* pKey, void* pArg)
{
    alignas(16) Entry_140AB4530 entry;
    entry = table.sub_0000000140AB4D30(pKey);
    if (entry.pObject == nullptr)
        return false;
    return sub_0000000140A7DEB0(entry.pObject, entry.nIndex, pArg);
}
