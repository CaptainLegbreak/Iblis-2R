#include <new>
struct GrowArray_1400EDA80 { void* pData; unsigned long long nCount; unsigned long long nCapacity : 63; unsigned long long bFlag : 1; void PushBack(const int& value); };
struct IntArray_00000001402675C0;
void* sub_00000001400EDA80(GrowArray_1400EDA80* pArray, unsigned long long nMinimum); // 0x00000001400EDA80
void sub_00000001402675C0(IntArray_00000001402675C0* pArray, int* pDest); // 0x00000001402675C0
// 0x000000014036D870
void GrowArray_1400EDA80::PushBack(const int& value)
{
    const int* pValue = &value;
    int* pData = static_cast<int*>(this->pData);
    unsigned long long nIndex = pValue - pData;
    unsigned long long nCapacity = this->nCapacity;
    if (this->nCount == nCapacity && nCapacity + 1 > nCapacity)
    {
        pData = static_cast<int*>(sub_00000001400EDA80(this, nCapacity + 1));
        sub_00000001402675C0(reinterpret_cast<IntArray_00000001402675C0*>(this), pData);
        this->bFlag = 0;
        this->pData = pData;
    }
    int* pEnd = pData + this->nCount;
    if (nIndex < this->nCount) pValue = pData + nIndex;
    new (pEnd) int(*pValue);
    ++this->nCount;
}
