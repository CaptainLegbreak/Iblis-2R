// 0x00000001411EFD60  sets the state of the object at +0x18 → +0x7C0 to 2, resets it (0x1411D3590), then continues
// with 0x1411DE380 and the constant record 0x141E93BB0
// D2R-only.

struct sub_00000001411D3590_Buffer
{
    void* pData;                                     // +0x00
    void* pEnd;                                      // +0x08
    void* pCapacity;                                 // +0x10
    char _unk0x18[0x18];
    int nState;                                      // +0x30
};

struct sub_00000001411EFD60_Owner
{
    char _unk0x000[0x7C0];
    sub_00000001411D3590_Buffer* pItem;                  // +0x7C0
};

struct sub_00000001411EFD60_Object
{
    char _unk0x00[0x18];
    sub_00000001411EFD60_Owner* pOwner;                // +0x18
};

extern const char g_0000000141E93BB0[];   // 0x0000000141E93BB0

void sub_00000001411D3590(sub_00000001411D3590_Buffer* pItem);   // 0x00000001411D3590
void sub_00000001411DE380(sub_00000001411EFD60_Object* pObject, const void* pRecord);   // 0x00000001411DE380

// 0x00000001411EFD60
void sub_00000001411EFD60(sub_00000001411EFD60_Object* pObject)
{
    sub_00000001411D3590_Buffer* pItem = pObject->pOwner->pItem;
    pItem->nState = 2;
    sub_00000001411D3590(pItem);
    sub_00000001411DE380(pObject, g_0000000141E93BB0);
}
