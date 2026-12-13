struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};

struct sub_0000000140069E80_Slot
{
    unsigned long long nTagged;             // 0x00
};

void sub_000000014005F1C0(sub_0000000140069E80_Slot* pSlot);   // 0x000000014005F1C0
void sub_000000014084CCB0(void* pData);   // 0x000000014084CCB0

struct Element_00000001408530F0
{
    void* pData;                            // 0x000
    sub_0000000140069E80_Slot tCallback;    // 0x008
    char aPadding[0x110 - 0x10];
};

// 0x00000001408530F0
void sub_00000001408530F0(Element_00000001408530F0* pFirst, Element_00000001408530F0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        sub_0000000140069E80_Object* pObject;
        if (*(unsigned char*)&pFirst->tCallback & 1)
            pObject = (sub_0000000140069E80_Object*)(pFirst->tCallback.nTagged & ~1ull);
        else
            pObject = (sub_0000000140069E80_Object*)&pFirst->tCallback;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(&pFirst->tCallback);
        }
        if (pFirst->pData)
            sub_000000014084CCB0(pFirst->pData);
    }
}
