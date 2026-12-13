struct Handle_1410C1CF0
{
	void* pObject;

	Handle_1410C1CF0() : pObject(nullptr) {}
};

struct Dims_1410C1C80 { int nWidth; int nHeight; int nDepth; };
struct Resource_1410C1C80 { char aPad[0x10]; void* pData; };

Handle_1410C1CF0 sub_00000001410C19A0(void* pOwner, void* pName, int nType, int nMode, void* pContext);   // 0x00000001410C19A0
void sub_00000001410DB760(void* pDest, void* pSource, unsigned int nSize);   // 0x00000001410DB760

// 0x00000001410C1C80
Handle_1410C1CF0 sub_00000001410C1C80(void* pOwner, Dims_1410C1C80* pDims, void* pUnused3, int nMode, void* pContext)
{
	Handle_1410C1CF0 tHandle = sub_00000001410C19A0(pOwner, pDims, 6, nMode, pContext);
	if (tHandle.pObject)
	{
		void* pData = ((Resource_1410C1C80*)tHandle.pObject)->pData;
		sub_00000001410DB760(pData, pData, pDims->nWidth * (pDims->nDepth * pDims->nHeight) * sizeof(float));
	}
	return tHandle;
}
