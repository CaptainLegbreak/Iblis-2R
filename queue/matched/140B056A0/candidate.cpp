#include <cstddef>
#include <cstring>

typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

struct ListNode_140B056A0
{
	void* pData;                           // 0x00
	ListNode_140B056A0* pNext;             // 0x08
};

struct Object_140B05560
{
	void* p00;                             // 0x00
	char unk0x08[0x1C - 0x08];
	unsigned int nFlags;                   // 0x1C
	char unk0x20[0x50 - 0x20];
	ListNode_140B056A0* pList50;           // 0x50
	ListNode_140B056A0* pList58;           // 0x58
	void* p60;                             // 0x60
	void* p68;                             // 0x68
	void* p70;                             // 0x70
	void* p78;                             // 0x78
	int n80;                               // 0x80
	int n84;                               // 0x84
	void* p88;                             // 0x88
	void* p90;                             // 0x90
	char unk0x98[0x1B8 - 0x98];
	long long n1B8;                        // 0x1B8
};

void sub_0000000140B05560(Object_140B05560* pThis);   // 0x0000000140B05560

static void FreeList(ListNode_140B056A0* pNode)
{
	while (pNode)
	{
		ListNode_140B056A0* pNext = pNode->pNext;
		gpfn_00000001418A86E8(pNode->pData);
		pNode->pData = nullptr;
		gpfn_00000001418A86E8(pNode);
		pNode = pNext;
	}
}

// Releases the object's lists and buffers and clears it back to its initial state, keeping its first member.
// 0x0000000140B056A0
void sub_0000000140B056A0(Object_140B05560* pThis)
{
	sub_0000000140B05560(pThis);

	FreeList(pThis->pList50);
	if (pThis->nFlags & 1)
		FreeList(pThis->pList58);

	gpfn_00000001418A86E8(pThis->p60);
	pThis->p60 = nullptr;
	gpfn_00000001418A86E8(pThis->p70);
	pThis->p70 = nullptr;
	gpfn_00000001418A86E8(pThis->p68);

	void* p00 = pThis->p00;
	memset(pThis, 0, 0x84);
	memset(&pThis->n84, 0, offsetof(Object_140B05560, n1B8) - offsetof(Object_140B05560, n84));
	pThis->p00 = p00;
	pThis->n80 = 0;
	pThis->p88 = nullptr;
	pThis->p90 = nullptr;
	pThis->n1B8 = 1;
}
