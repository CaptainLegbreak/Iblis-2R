union Token
{
    void* pointer;
    int integer;
};

struct Element
{
    int nHash;                      // 0x00
    Token value;                    // 0x08
    Token key;                      // 0x10
};

typedef void (*Deleter)(void* p);

struct HashTable
{
    Element* pElements;             // 0x00
    void* pKeyHasher;
    void* pKeyComparator;
    void* pValueComparator;
    Deleter pKeyDeleter;            // 0x20
    Deleter pValueDeleter;          // 0x28
};

// Fills an element of the hash table. The old key goes to the table's key deleter unless it is the new one; the old
// value does the same when the table has a deleter for values, otherwise it is returned.
// 0x00000001413A5CF0
Token sub_00000001413A5CF0(HashTable* pTable, Element* pElement, int nHash, Token key, Token value)
{
    Token oldValue = pElement->value;
    if (pTable->pKeyDeleter != nullptr && pElement->key.pointer != nullptr && pElement->key.pointer != key.pointer)
        (*pTable->pKeyDeleter)(pElement->key.pointer);
    if (pTable->pValueDeleter != nullptr)
    {
        if (oldValue.pointer != nullptr && oldValue.pointer != value.pointer)
            (*pTable->pValueDeleter)(oldValue.pointer);
        oldValue.pointer = nullptr;
    }
    pElement->key = key;
    pElement->value = value;
    pElement->nHash = nHash;
    return oldValue;
}
