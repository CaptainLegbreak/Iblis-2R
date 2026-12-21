// Looks a key binding up in a hash of bindings: first by the key's character (MapVirtualKeyW) with the modifiers,
// then by the modifiers and the virtual key itself; on a hit writes the binding's two values and returns true.
extern "C" __declspec(dllimport) unsigned int __stdcall MapVirtualKeyW(unsigned int uCode, unsigned int uMapType);

struct Binding_140BC0410
{
    unsigned int nHash;                     // 0x00
    char unk0x04[0x28 - 0x04];
    unsigned int nKey;                      // 0x28
    int nValue0;                            // 0x30
    int nValue1;                            // 0x34
};

struct Bucket_140BC0410
{
    int nLinkOffset;                        // 0x00
    char unk0x04[0x10 - 0x04];
    Binding_140BC0410* pHead;               // 0x10
};

inline int IsEnd_140BC0410(Binding_140BC0410* pNode)
{
    if (((unsigned long long)pNode & 1) || !pNode)
        return 1;
    return 0;
}

inline Binding_140BC0410* Head_140BC0410(Bucket_140BC0410* pBucket)
{
    Binding_140BC0410* pHead = pBucket->pHead;
    return IsEnd_140BC0410(pHead) ? nullptr : pHead;
}

struct Table_140BC0410
{
    char unk0x00[0x38];
    Bucket_140BC0410* pBuckets;             // 0x38
    char unk0x40[0x48 - 0x40];
    unsigned int nMask;                     // 0x48

    Binding_140BC0410* Find(unsigned int nKey)
    {
        if (nMask == 0xFFFFFFFF)
            return nullptr;
        Bucket_140BC0410* pBucket = &pBuckets[nKey & nMask];
        Binding_140BC0410* pNode = Head_140BC0410(pBucket);
        while (!IsEnd_140BC0410(pNode))
        {
            if (pNode->nHash == nKey && pNode->nKey == nKey)
                return pNode;
            pNode = *(Binding_140BC0410**)((char*)pNode + pBucket->nLinkOffset + 8);
        }
        return nullptr;
    }
};

// 0x0000000140BC0410
bool sub_0000000140BC0410(Table_140BC0410* pTable, unsigned int nModifiers, unsigned int nVirtualKey, int* pValue0, int* pValue1)
{
    const unsigned int nCharKey = (unsigned short)MapVirtualKeyW(nVirtualKey, 2) | (nModifiers << 22) | 0x200000;
    Binding_140BC0410* pBinding = pTable->Find(nCharKey);
    if (!pBinding)
        pBinding = pTable->Find((nModifiers << 8) | nVirtualKey);
    if (!pBinding)
        return false;
    *pValue0 = pBinding->nValue0;
    *pValue1 = pBinding->nValue1;
    return true;
}
