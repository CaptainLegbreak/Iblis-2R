#include "D2Assert.h"

struct Pair
{
	float x;
	float y;
};

struct Object140128690
{
	char pad00[0x5C];
	Pair field5C;        // +0x5C
};

void* sub_000000014006EC60(Object140128690* pObject);   // 0x000000014006EC60
void sub_00000001401300B0(Object140128690* pObject, float fValue);   // 0x00000001401300B0

// 0x0000000140128690
void sub_0000000140128690(Object140128690* pObject, float fValue)
{
	if (sub_000000014006EC60(pObject))
	{
		D2_ASSERT(pObject);
		pObject->field5C.x = 0.0f;
		pObject->field5C.y = 0.0f;
	}
	sub_00000001401300B0(pObject, fValue);
}
