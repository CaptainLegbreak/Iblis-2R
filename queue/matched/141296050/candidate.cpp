struct sub_0000000141296050_Text
{
    const char* pText;
    unsigned long long nLength;
};

struct sub_0000000141296050_Store
{
    virtual void Unknown00() = 0;
    virtual bool IsReadOnly() = 0;

    unsigned char aMap[1];
};

void* sub_00000001400844F0(void* pMap, const void* pKey);   // 0x00000001400844F0
// iblis: differs this unit's own view of the types; same registers and sizes
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// 0x0000000141296050
void sub_0000000141296050(sub_0000000141296050_Store* pStore, const void* pKey, const sub_0000000141296050_Text* pValue)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    [&, pStore]() mutable
    {
        auto& pStore2 = pStore;
        if (!pStore2->IsReadOnly())
        {
            void* pString = sub_00000001400844F0(pStore2->aMap, pKey);
            ((String_1400357E0*)pString)->assign(pValue->pText, pValue->nLength);
        }
    }();
}
