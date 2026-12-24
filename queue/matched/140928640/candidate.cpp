
#include <cstring>

struct Element_140928640
{
	char aData[0x30];
};

struct Source_140928640
{
	Element_140928640* pData;   // +0x00
};

struct Target_140928640
{
	void* p00;
	Element_140928640* pData;   // +0x08
};

struct Copier_140928640
{
	void* p00;
	Source_140928640* pSource;   // +0x08

	void Copy(Target_140928640** ppTarget, const unsigned int* pnFirst, const unsigned int* pnCount);
};

// 0x0000000140928640
void Copier_140928640::Copy(Target_140928640** ppTarget, const unsigned int* pnFirst, const unsigned int* pnCount)
{
	memcpy((*ppTarget)->pData, &pSource->pData[*pnFirst], *pnCount * sizeof(Element_140928640));
}
