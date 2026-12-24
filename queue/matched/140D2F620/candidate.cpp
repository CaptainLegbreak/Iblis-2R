struct Holder_0000000140CDA760
{
    unsigned char aUnknown00[8];
    void* pQueue;
};

struct sub_0000000140D2F620_Object
{
    unsigned char aUnknown00[0x38];
    unsigned char aCallbackData[8];
    void (*pfnDone)(void*);
    unsigned char aUnknown48[0x68];
    void (*pfnCallback)(void*);
};

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8
void sub_0000000140D2FC80(void* pData);   // 0x0000000140D2FC80
void sub_0000000140CFDC00(void* pQueue, sub_0000000140D2F620_Object* pObject);   // 0x0000000140CFDC00

// 0x0000000140D2F620
int sub_0000000140D2F620(sub_0000000140D2F620_Object* pObject)
{
    if (pObject->pfnCallback != nullptr)
    {
        pObject->pfnDone = sub_0000000140D2FC80;
        pObject->pfnCallback(pObject->aCallbackData);
    }
    sub_0000000140CFDC00(g_00000001418A95B8->pQueue, pObject);
    return 0;
}
