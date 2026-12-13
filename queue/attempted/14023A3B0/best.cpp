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

void* sub_0000000140239E10(ListNode* pList);   // 0x0000000140239E10

// Unlinks every element from the list (TSList::UnlinkAll); field00's low dword is the list's link offset.
// 0x000000014023A3B0
void sub_000000014023A3B0(ListNode* pList)
{
	while (void* pElement = sub_0000000140239E10(pList))
	{
		TSLink* pLink = (TSLink*)((char*)pElement + *(int*)&pList->field00);
		pLink->Unlink();
	}
}
