struct sub_000000014131C600_Text
{
    const char* pText;
    unsigned long long nLength;
};

struct sub_000000014131C600_Store
{
    virtual void Unknown00() = 0;
    virtual bool IsReadOnly() = 0;

    unsigned char aMap[1];
};

void* sub_0000000140095090(void* pMap, const void* pKey);   // 0x0000000140095090
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

// 0x000000014131C600
void sub_000000014131C600(sub_000000014131C600_Store* pStore, const void* pKey, const sub_000000014131C600_Text* pValue)
{
    if (!pStore->IsReadOnly())
    {
        void* pString = sub_0000000140095090(pStore->aMap, pKey);
        sub_0000000140069E00(pString, pValue->pText, pValue->nLength);
    }
}
