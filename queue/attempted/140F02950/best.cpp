struct Entry_140F02950 { char pad[0x18]; unsigned int nFlags; };
struct EntryList_140F02950 { Entry_140F02950** pData; unsigned int nCount; unsigned int nCapacity; };
struct Items_140F02950 { char pad[0x38]; unsigned int nCount; };
struct Info_140F02950 { char pad[0x10]; Items_140F02950** ppItems; };
struct Store_140F02950 { char pad[0x30]; void** pItems; };
struct Callback_140F02950 { void* pObject; void* pfnHandler; };
struct Owner_140F02950;
struct Sink_140F02950;
void sub_000000014078ACB0(Sink_140F02950* pSink, Owner_140F02950* pOwner, Callback_140F02950* pCallback);   // 0x000000014078ACB0
struct Owner_140F02950 {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual Info_140F02950* GetInfo();    // +0x20
    virtual Store_140F02950* GetStore();  // +0x28
    char pad[0x38];
    Sink_140F02950* pSink;                // +0x40
};
bool sub_0000000140F02730(Owner_140F02950* pOwner, EntryList_140F02950* pList);   // 0x0000000140F02730
void* sub_000000014077C090(void* pItem);   // 0x000000014077C090
void sub_00000001407854A0(Owner_140F02950* pOwner, void* pItem, void* pValue);   // 0x00000001407854A0
void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
void sub_000000014077B5F0();   // 0x000000014077B5F0
typedef void (*Free_00000001405A5060)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void*, int);   // 0x0000000140771F10

// 0x0000000140F02950
void sub_0000000140F02950(Owner_140F02950* pOwner)
{
    EntryList_140F02950 list;
    list.pData = nullptr;
    *(unsigned long long*)&list.nCount = 0;
    if (sub_0000000140F02730(pOwner, &list)) {
        unsigned int nItems = (*pOwner->GetInfo()->ppItems)->nCount;
        for (unsigned int i = 0; i < nItems; i++) {
            void* pItem = pOwner->GetStore()->pItems[i];
            sub_00000001407854A0(pOwner, pItem, sub_000000014077C090(pItem));
        }
        for (unsigned int i = 0; i < list.nCount; i++) {
            Entry_140F02950* pEntry = list.pData[i];
            if (!(pEntry->nFlags & 0x7fffffff)) {
                Callback_140F02950 callback;
                callback.pfnHandler = (void*)&sub_000000014077B5F0;
                callback.pObject = sub_00000001402DCFB0(pEntry);
                if (pOwner->pSink)
                    sub_000000014078ACB0(pOwner->pSink, pOwner, &callback);
            }
        }
    }
    if (list.pData) {
        if (g_0000000141CF8068) g_0000000141CF8068(list.pData, 0);
        else sub_0000000140771F10(list.pData, 0);
    }
}
