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
};

void sub_000000014023A3B0(ListNode* pNode);   // 0x000000014023A3B0

// 0x0000000140239E30
void sub_0000000140239E30(ListNode* pNode)
{
	sub_000000014023A3B0(pNode);
	pNode->m_link.Unlink();
}
