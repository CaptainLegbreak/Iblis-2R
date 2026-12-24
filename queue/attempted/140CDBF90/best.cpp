struct sub_0000000140CDBF90_Handler
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Handle(void* pArg1, void* pArg2, void* pArg3, int nArg4, int nArg5);
};

struct sub_0000000140CDBF90_Object
{
    char pad0x000[0x138];
    sub_0000000140CDBF90_Handler* pHandler; // 0x138
};

// 0x0000000140CDBF90
int sub_0000000140CDBF90(sub_0000000140CDBF90_Object** ppObject, void* pArg1, void* pArg2, void* pArg3, int nArg4, int nArg5)
{
    sub_0000000140CDBF90_Object* pObject = *ppObject;
    if (pObject != nullptr)
    {
        if (pObject->pHandler != nullptr)
        {
            pObject->pHandler->Handle(pArg1, pArg2, pArg3, nArg4, nArg5);
        }
        return 0;
    }
    return 0x24;
}
