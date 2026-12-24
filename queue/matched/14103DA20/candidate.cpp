struct Handle_14103DA20
{
	void* pObject;

	Handle_14103DA20() : pObject(nullptr) {}
};

Handle_14103DA20 sub_000000014103D6D0(void* pOwner, void* pName, int nType, int nMode, void* pContext);   // 0x000000014103D6D0

// 0x000000014103DA20
Handle_14103DA20 sub_000000014103DA20(void* pOwner, void* pName, void* pUnused3, void* pUnused4, void* pContext)
{
	return sub_000000014103D6D0(pOwner, pName, 6, 4, pContext);
}
