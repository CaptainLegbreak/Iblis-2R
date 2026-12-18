// Notifies the listener at +0x60 (its virtual function at +0xA0) with the object, when there is one; always true.

struct sub_0000000140A7CA30_Object;

struct sub_0000000140A7CA30_Listener;

struct sub_0000000140A7CA30_ListenerVTable
{
    void* pfUnknown[0x14];                                                                                   // +0x00
    void (*pfNotify)(sub_0000000140A7CA30_Listener* pThis, sub_0000000140A7CA30_Object* pObject);             // +0xA0
};

struct sub_0000000140A7CA30_Listener
{
    sub_0000000140A7CA30_ListenerVTable* pVTable;    // +0x00
};

struct sub_0000000140A7CA30_Object
{
    char _unk0x00[0x60];
    sub_0000000140A7CA30_Listener* pListener;        // +0x60
};

// 0x0000000140A7CA30
bool sub_0000000140A7CA30(sub_0000000140A7CA30_Object* pObject)
{
    if (pObject->pListener)
    {
        pObject->pListener->pVTable->pfNotify(pObject->pListener, pObject);
    }

    return true;
}
