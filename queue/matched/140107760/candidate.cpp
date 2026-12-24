#include "D2Assert.h"

struct Pair
{
	float x;
	float y;
};

struct Object140107760
{
	char pad00[0x5C];
	Pair field5C;        // +0x5C
};

void* sub_0000000140067500(Object140107760* pObject);   // 0x0000000140067500
void sub_000000014010EBA0(Object140107760* pObject, float fValue);   // 0x000000014010EBA0

// 0x0000000140107760
void sub_0000000140107760(Object140107760* pObject, float fValue)
{
	if (sub_0000000140067500(pObject))
	{
		D2_ASSERT(pObject);
		pObject->field5C.x = 0.0f;
		pObject->field5C.y = 0.0f;
	}
	sub_000000014010EBA0(pObject, fValue);
}
