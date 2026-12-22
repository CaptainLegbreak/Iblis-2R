struct Entry_140F86C80 { char pad[0x18]; unsigned int nFlags; };
struct EntryList_140F86C80 { Entry_140F86C80** pData; unsigned int nCount; unsigned int nCapacity; };
struct Items_140F86C80 { char pad[0x38]; unsigned int nCount; };
struct Info_140F86C80 { char pad[0x10]; Items_140F86C80** ppItems; };
struct Store_140F86C80 { char pad[0x30]; void** pItems; };
struct Callback_140F86C80 { void* pObject; void* pfnHandler; };
struct Owner_140F86C80;
struct Sink_140F86C80;
void sub_00000001407FBDD0(Sink_140F86C80* pSink, Owner_140F86C80* pOwner, Callback_140F86C80* pCallback);   // 0x00000001407FBDD0
struct Owner_140F86C80 {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual Info_140F86C80* GetInfo();    // +0x20
    virtual Store_140F86C80* GetStore();  // +0x28
    char pad[0x38];
    Sink_140F86C80* pSink;                // +0x40
};
bool sub_0000000140F86A60(Owner_140F86C80* pOwner, EntryList_140F86C80* pList);   // 0x0000000140F86A60
void* sub_00000001407ED1B0(void* pItem);   // 0x00000001407ED1B0
void sub_00000001407F65C0(Owner_140F86C80* pOwner, void* pItem, void* pValue);   // 0x00000001407F65C0
void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
void sub_00000001407EC710();   // 0x00000001407EC710
typedef void (*Free_0000000140614050)(void*, int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void*, int);   // 0x00000001407E3030

// 0x0000000140F86C80
void sub_0000000140F86C80(Owner_140F86C80* pOwner)
{
    EntryList_140F86C80 list;
    list.pData = nullptr;
    *(unsigned long long*)&list.nCount = 0;
    if (sub_0000000140F86A60(pOwner, &list)) {
        unsigned int nItems = (*pOwner->GetInfo()->ppItems)->nCount;
        for (unsigned int i = 0; i < nItems; i++) {
            void* pItem = pOwner->GetStore()->pItems[i];
            sub_00000001407F65C0(pOwner, pItem, sub_00000001407ED1B0(pItem));
        }
        for (unsigned int i = 0; i < list.nCount; i++) {
            Entry_140F86C80* pEntry = list.pData[i];
            if (!(pEntry->nFlags & 0x7fffffff)) {
                Callback_140F86C80 callback;
                callback.pfnHandler = (void*)&sub_00000001407EC710;
                callback.pObject = sub_00000001403264A0(pEntry);
                if (pOwner->pSink)
                    sub_00000001407FBDD0(pOwner->pSink, pOwner, &callback);
            }
        }
    }
    if (list.pData) {
        if (g_0000000141DE7278) g_0000000141DE7278(list.pData, 0);
        else sub_00000001407E3030(list.pData, 0);
    }
}
