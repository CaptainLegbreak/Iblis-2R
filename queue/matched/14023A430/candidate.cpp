// Ported by tools/clone_port.py from the verified 0x0000000140239E90 (HashTable::InternalNewNode): the same code once relocations are masked.
// iblis: std:c++17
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

// Storm TSList: link offset, then the terminator link (24 bytes)
struct ListNode
{
	int m_linkoffset;     // +0x00
	int pad04;
	TSLink m_link;        // +0x08 terminator

	inline TSLink* Link(void* ptr)
	{
		return ptr ? (TSLink*)((char*)ptr + m_linkoffset) : &m_link;
	}

	inline void* Head()
 {
     void* pNext = m_link.m_next;
     int bTerminator = ((__int64)pNext & 1) || !pNext;
     if (bTerminator)
     {
         return nullptr;
     }
     else
     {
         return pNext;
     }
 }

	inline void LinkToTail(void* ptr)
	{
		TSLink* pLink = Link(ptr);
		pLink->Unlink();
		TSLink* pTail = m_link.m_prevlink;
		pLink->m_prevlink = pTail;
		pLink->m_next = pTail->m_next;
		pTail->m_next = ptr;
		m_link.m_prevlink = pLink;
	}
};

void sub_000000014023A3B0(ListNode* pList);   // 0x000000014023A3B0

struct SlotArray
{
	unsigned m_count;     // +0x00
	unsigned pad04;
	ListNode* m_data;     // +0x08
	unsigned m_alloc;     // +0x10
	unsigned pad14;
};

struct ListArray_14023AE30
{
    void SetCount(unsigned int nNew);   // 0x000000014023AE30
};

// Storm TSHashTable
struct HashTable
{
	virtual void Slot0();
	virtual void* InternalNew(ListNode* pSlotList);

	ListNode m_fulllist;       // +0x08
	unsigned m_fillrate;       // +0x20
	unsigned pad24;
	SlotArray m_slotlistarray; // +0x28
	unsigned m_slotmask;       // +0x40
	unsigned m_maxslots;       // +0x44

	void* sub_000000014023A430(unsigned nHashVal);
};

void sub_000000014023AC10(HashTable* pTable, unsigned nSlots);   // 0x000000014023AC10

// Allocates a node for the hash value: initializes the slot lists on first use, grows the table
// when a slot list gets crowded, then links the new node to the tail of the full list.
// 0x000000014023A430
void* HashTable::sub_000000014023A430(unsigned nHashVal)
{
    if (m_slotmask == -1)
    {
        m_slotmask = 3;
        ((ListArray_14023AE30*)(&m_slotlistarray))->SetCount(4);
        for (unsigned i = 0; i <= m_slotmask; ++i)
        {
            ListNode* pSlot = &m_slotlistarray.m_data[i];
            if (pSlot->m_linkoffset != 8)
            {
                sub_000000014023A3B0(pSlot);
                pSlot->m_linkoffset = 8;
                pSlot->m_link.m_prevlink = &pSlot->m_link;
                pSlot->m_link.m_next = (void*)((__int64)&pSlot->m_link | 1);
            }
        }
    }

    unsigned nSlot = nHashVal & m_slotmask;
    if (m_slotmask < m_maxslots - 1)
    {
        if (m_fillrate > 3)
        {
            m_fillrate = m_fillrate - 3;
        }
        else
        {
            m_fillrate = 0;
        }
        ListNode* pSlot = &m_slotlistarray.m_data[nSlot];
        void* pNode = pSlot->Head();
        while (!((__int64)pNode & 1) && pNode)
        {
            pNode = ((TSLink*)((char*)pNode + pSlot->m_linkoffset))->m_next;
            if (++m_fillrate <= 13)
                continue;
            m_fillrate = 0;
            sub_000000014023AC10(this, m_slotmask * 2 + 2);
            nSlot = nHashVal & m_slotmask;
            break;
        }
    }

    void* pNode = InternalNew(&m_slotlistarray.m_data[nSlot]);
    m_fulllist.LinkToTail(pNode);
    return pNode;
}
