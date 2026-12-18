// Looks the key up (0x14111A8B0 with 0, true) and, when found, applies the index (0x14111AB80); returns whether it
// was found. Written from the disassembly.

int sub_000000014111A8B0(void* pObject, void* pKey, int nStart, bool bFlag);   // 0x000000014111A8B0
void sub_000000014111AB80(void* pObject, int nIndex);   // 0x000000014111AB80

// 0x000000014111AB40
bool sub_000000014111AB40(void* pObject, void* pKey)
{
    const int nIndex = sub_000000014111A8B0(pObject, pKey, 0, true);
    if (nIndex >= 0)
    {
        sub_000000014111AB80(pObject, nIndex);
        return true;
    }

    return false;
}
