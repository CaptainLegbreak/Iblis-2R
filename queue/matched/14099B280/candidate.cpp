extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Element_14099B280
{
	char aData[0x30];
};

struct Source_14099B280
{
	Element_14099B280* pData;   // +0x00
};

struct Target_14099B280
{
	void* p00;
	Element_14099B280* pData;   // +0x08
};

struct Copier_14099B280
{
	void* p00;
	Source_14099B280* pSource;   // +0x08

	void Copy(Target_14099B280** ppTarget, const unsigned int* pnFirst, const unsigned int* pnCount);
};

// 0x000000014099B280
void Copier_14099B280::Copy(Target_14099B280** ppTarget, const unsigned int* pnFirst, const unsigned int* pnCount)
{
	memcpy((*ppTarget)->pData, &pSource->pData[*pnFirst], *pnCount * sizeof(Element_14099B280));
}
