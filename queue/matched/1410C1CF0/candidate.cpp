struct Handle_1410C1CF0
{
	void* pObject;

	Handle_1410C1CF0() : pObject(nullptr) {}
};

Handle_1410C1CF0 sub_00000001410C19A0(void* pOwner, void* pName, int nType, int nMode, void* pContext);   // 0x00000001410C19A0

// 0x00000001410C1CF0
Handle_1410C1CF0 sub_00000001410C1CF0(void* pOwner, void* pName, void* pUnused3, void* pUnused4, void* pContext)
{
	return sub_00000001410C19A0(pOwner, pName, 6, 4, pContext);
}
