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

struct Node_1401F4CE0
{
	void* field00;        // +0x00
	TSLink m_link;        // +0x08
	TSLink m_link2;       // +0x18
};

// Takes a node out of both lists it is linked into, when it is linked.
// 0x00000001401F4CE0
void sub_00000001401F4CE0(void* pList, Node_1401F4CE0* pNode)
{
	if (!pNode->m_link.m_next)
		return;
	pNode->m_link.Unlink();
	pNode->m_link2.Unlink();
}
