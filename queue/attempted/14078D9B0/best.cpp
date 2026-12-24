struct sub_000000014078D9B0_Array
{
    void** pData;                           // 0x00
    unsigned int nCount;                    // 0x08

    void* const* begin() const { return pData; }
    void* const* end() const { return pData + nCount; }
};

struct sub_000000014078D9B0_Visitor
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Visit(void* pItem);

    void VisitAll(const sub_000000014078D9B0_Array& tArray);
};

// 0x000000014078D9B0
void sub_000000014078D9B0_Visitor::VisitAll(const sub_000000014078D9B0_Array& tArray)
{
    for (void* pItem : tArray)
    {
        Visit(pItem);
    }
}
