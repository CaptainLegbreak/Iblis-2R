// 0x0000000141611780  frees the buffer at +0x00 (0x1412DF008) and resets the container's fields
// D2R-only (library-style container reset).

struct sub_0000000141611780_Object
{
    void* pData;                                       // +0x00
    void* p08;                                         // +0x08
    void* p10;                                         // +0x10
    int n18;                                           // +0x18
    char _unk0x1C[0x0C];
    void* p28;                                         // +0x28
    void* p30;                                         // +0x30
};

void sub_00000001412DF008(void* pMemory);   // 0x00000001412DF008

// 0x0000000141611780
void sub_0000000141611780(sub_0000000141611780_Object* pObject)
{
    if (pObject->pData)
    {
        sub_00000001412DF008(pObject->pData);
    }
    pObject->pData = nullptr;
    pObject->p08 = nullptr;
    pObject->p10 = nullptr;
    pObject->n18 = 0;
    pObject->p28 = nullptr;
    pObject->p30 = nullptr;
}
