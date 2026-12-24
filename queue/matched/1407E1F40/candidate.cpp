struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
};

struct sub_0000000140064930_Slot
{
    unsigned long long nTagged;             // 0x00
};

void sub_000000014005EF70(sub_0000000140064930_Slot* pSlot);   // 0x000000014005EF70
void sub_00000001407DBB70(void* pData);   // 0x00000001407DBB70

struct Element_14152C700
{
    void* pData;                            // 0x000
    sub_0000000140064930_Slot tCallback;    // 0x008
    char aPadding[0x110 - 0x10];
};

// 0x00000001407E1F40
void sub_00000001407E1F40(Element_14152C700* pFirst, Element_14152C700* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        sub_0000000140064930_Object* pObject;
        if (*(unsigned char*)&pFirst->tCallback & 1)
            pObject = (sub_0000000140064930_Object*)(pFirst->tCallback.nTagged & ~1ull);
        else
            pObject = (sub_0000000140064930_Object*)&pFirst->tCallback;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70(&pFirst->tCallback);
        }
        if (pFirst->pData)
            sub_00000001407DBB70(pFirst->pData);
    }
}
