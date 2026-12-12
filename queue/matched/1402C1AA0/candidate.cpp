struct Object_00000001402C1AA0
{
	char aPad00[0x30];
	void* p30;                      // +0x30
	char aPad38[0x10];
	void* p48;                      // +0x48
	int n50;                        // +0x50
	int n54;                        // +0x54
};

void sub_00000001402DBF10(bool bFirst, void* p48, void* p30, bool bSecond, int n50, int n54);   // 0x00000001402DBF10

// 0x00000001402C1AA0
void sub_00000001402C1AA0(Object_00000001402C1AA0* pObject, bool bFirst, bool bSecond)
{
	sub_00000001402DBF10(bFirst, pObject->p48, pObject->p30, bSecond, pObject->n50, pObject->n54);
}
