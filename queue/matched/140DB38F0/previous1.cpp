struct sub_0000000140DB38F0_Manager
{
    unsigned char aUnknown00[8];
    void* pQueue;
};

struct sub_0000000140DB38F0_Object
{
    unsigned char aUnknown00[0x38];
    unsigned char aCallbackData[8];
    void (*pfnDone)(void*);
    unsigned char aUnknown48[0x68];
    void (*pfnCallback)(void*);
};

extern sub_0000000140DB38F0_Manager* g_0000000141998658;   // 0x0000000141998658
void sub_0000000140DB3F50(void* pData);   // 0x0000000140DB3F50
void sub_0000000140D81ED0(void* pQueue, sub_0000000140DB38F0_Object* pObject);   // 0x0000000140D81ED0

// 0x0000000140DB38F0
int sub_0000000140DB38F0(sub_0000000140DB38F0_Object* pObject)
{
    if (pObject->pfnCallback != nullptr)
    {
        pObject->pfnDone = sub_0000000140DB3F50;
        pObject->pfnCallback(pObject->aCallbackData);
    }
    sub_0000000140D81ED0(g_0000000141998658->pQueue, pObject);
    return 0;
}
