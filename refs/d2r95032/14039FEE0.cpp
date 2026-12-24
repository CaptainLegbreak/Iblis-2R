// Predicate that compares three values with the ones captured by reference.
struct CaptureStrc
{
	void* pUnk00;                       // +0x00
	const int* pValue0;                 // +0x08
	const int* pValue1;                 // +0x10
	const int* pValue2;                 // +0x18
};

// 0x000000014039FEE0
bool sub_000000014039FEE0(const CaptureStrc* pThis, const int& nValue0, const int& nValue1, const int& nValue2)
{
	return nValue0 == *pThis->pValue0 && nValue1 == *pThis->pValue1 && nValue2 == *pThis->pValue2;
}
