struct sub_0000000140ABBC20_Item { virtual void Destroy(int nFlags); };
struct sub_0000000140ABBC20_Alloc { virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void Free(void* p); };
sub_0000000140ABBC20_Alloc* sub_0000000140AB60C0();   // 0x0000000140AB60C0
// iblis: differs only the allocator interface (Free at slot 4) is used here
struct sub_0000000140ABBC20_Obj { void* pVtbl; sub_0000000140ABBC20_Item* pItem; char pad[0x42C]; bool bActive; };

// 0x0000000140ABBC20
void sub_0000000140ABBC20(sub_0000000140ABBC20_Obj* pThis)
{
    sub_0000000140ABBC20_Item* pItem = pThis->pItem;
    pThis->bActive = false;
    sub_0000000140ABBC20_Alloc* pAlloc = sub_0000000140AB60C0();
    if (pItem)
    {
        pItem->Destroy(0);
        pAlloc->Free(pItem);
    }
    pThis->pItem = 0;
}
