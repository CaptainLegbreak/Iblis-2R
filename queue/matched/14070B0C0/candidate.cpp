const unsigned int* sub_0000000140708220(void* pTable);   // 0x0000000140708220

// True when no entry exists, when the entry is the empty hash and the key is a wildcard, or when the ids match.
// 0x000000014070B0C0
bool sub_000000014070B0C0(void* pTable, unsigned int nId, const unsigned int* pKey)
{
    const unsigned int* pEntry = sub_0000000140708220(pTable);
    if (pEntry == nullptr)
        return true;
    if (*pEntry == 0x811C9DC5 && (*pKey & 0xFFFFF) == 0xFFFFF)
        return true;
    return nId == *pKey;
}
