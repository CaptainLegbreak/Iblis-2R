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
// iblis: differs this unit's own view of the types; same registers and sizes
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// 0x000000014131C600
void sub_000000014131C600(sub_000000014131C600_Store* pStore, const void* pKey, const sub_000000014131C600_Text* pValue)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    [&, pStore]() mutable
    {
        auto& pStore2 = pStore;
        if (!pStore2->IsReadOnly())
        {
            void* pString = sub_0000000140095090(pStore2->aMap, pKey);
            ((String_140035890*)pString)->assign(pValue->pText, pValue->nLength);
        }
    }();
}
