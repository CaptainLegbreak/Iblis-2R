struct sub_00000001401021D0_Message
{
    unsigned char nUnknown00;
    unsigned char nType;
    unsigned short nValue;
    int nId;
};

void* sub_000000014006DD30(int nId, unsigned char nType);   // 0x000000014006DD30
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_00000001401CE990(void* pObject, int nValue);   // 0x00000001401CE990
void sub_00000001401CF010(void* pObject, int nValue);   // 0x00000001401CF010

// 0x00000001401021D0
void sub_00000001401021D0(const sub_00000001401021D0_Message* pMessage)
{
    void* pObject = sub_000000014006DD30(pMessage->nId, pMessage->nType);
    if (pObject != nullptr)
    {
        const int nValue = pMessage->nValue;
        sub_00000001401CE990(pObject, nValue);
        sub_00000001401CF010(pObject, nValue);
    }
}
