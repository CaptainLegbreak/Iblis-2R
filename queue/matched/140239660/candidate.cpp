// Storm intrusive list link (TSLink); a set low bit in m_next marks the list's own terminator link
struct TSLink
{
    TSLink* m_prevlink;   // +0x00
    void* m_next;         // +0x08

    inline TSLink* NextLink()
    {
        if (((__int64)m_next & 1) || !m_next)
            return (TSLink*)((__int64)m_next & ~(__int64)1);
        int nLinkOffset = (int)(__int64)this - (int)(__int64)m_prevlink->m_next;
        return (TSLink*)((char*)m_next + nLinkOffset);
    }

    inline void Unlink()
    {
        if (m_prevlink)
        {
            NextLink()->m_prevlink = m_prevlink;
            m_prevlink->m_next = m_next;
            m_prevlink = nullptr;
            m_next = nullptr;
        }
    }
};

struct ListNode
{
    void* field00;        // +0x00
    TSLink m_link;        // +0x08

    void UnlinkAll();
    ~ListNode()
    {
        UnlinkAll();
        m_link.Unlink();
    }
};

void sub_000000014023A3B0(ListNode* pNode);   // 0x000000014023A3B0
inline void ListNode::UnlinkAll() { sub_000000014023A3B0(this); }

struct Owner;
void sub_000000014023A2A0(Owner* owner);   // 0x000000014023A2A0
struct Owner
{
    unsigned int m_count;     // +0x00
    ListNode* m_data;         // +0x08
    unsigned int m_alloc;     // +0x10

    unsigned int Count() const { return m_count; }
    ListNode& operator[](unsigned int i) { return m_data[i]; }
    void Clear()
    {
        for (unsigned int i = 0; i < m_count; ++i)
            m_data[i].~ListNode();
        m_count = 0;
        sub_000000014023A2A0(this);
        m_alloc = 0;
        m_count = 0;
        m_data = nullptr;
    }
};

struct HashTable_140239660
{
    void* pad00;                            // 0x00
    ListNode m_fulllist;                    // 0x08
    unsigned int m_fullnessIndicator;       // 0x20
    char pad24[4];
    Owner m_slotlistarray;                  // 0x28
    unsigned int m_slotmask;                // 0x40

    void Clear();
};

// 0x0000000140239660
void HashTable_140239660::Clear()
{
    m_fullnessIndicator = 0;
    m_fulllist.UnlinkAll();
    for (unsigned int i = 0; i < m_slotlistarray.Count(); ++i)
        m_slotlistarray[i].UnlinkAll();
    m_slotmask = 0xFFFFFFFF;
    m_slotlistarray.Clear();
}
