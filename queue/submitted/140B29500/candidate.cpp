// Asks the owner's reader for one value by key and writes it back over the key; true when the read succeeded.
struct sub_0000000140B29500_Owner
{
    char unk0x000[0x138];
    void* pReader;   // +0x138
};

int sub_0000000140B217A0(void* pReader, void* pName, unsigned int nKey, unsigned int* pValue, void* pExtra, int nFlags, void* pOut);   // 0x0000000140B217A0

// 0x0000000140B29500
bool sub_0000000140B29500(sub_0000000140B29500_Owner* pThis, void* pName, unsigned long long* pKey)
{
    unsigned int nValue = 0;
    int nResult = sub_0000000140B217A0(pThis->pReader, pName, (unsigned int)*pKey, &nValue, nullptr, 0, nullptr);
    *pKey = nValue;
    return nResult != 0;
}
