struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };

struct ICallable_140064A40
{
	virtual void Destroy(bool bDelete);
};

// A type-erased callable with small-object storage.
struct Function_140064A40
{
	IAllocator_415AEB00* pAllocator;   // 0x00
	ICallable_140064A40* pCallable;    // 0x08
	char aStorage[0x18];               // 0x10

	void Reset()
	{
		if (pCallable)
		{
			pCallable->Destroy(false);
			if (pCallable != (ICallable_140064A40*)aStorage)
				pAllocator->Free(pCallable);
			pCallable = nullptr;
		}
	}
};

// An intrusive list hook.
struct Hook_140064A40
{
	Hook_140064A40* pNext;     // 0x00
	Hook_140064A40** ppPrev;   // 0x08

	void Unlink()
	{
		if (pNext)
		{
			*ppPrev = pNext;
			pNext->ppPrev = ppPrev;
		}
		ppPrev = nullptr;
		pNext = nullptr;
	}
};

struct Object_140064A40
{
	char unk0x00[0x08];
	Function_140064A40 tFunction;   // 0x08
	Hook_140064A40 tHook;           // 0x30
};

// Unlinks the object from its list, then destroys its callable.
// 0x0000000140064A40
void sub_0000000140064A40(Object_140064A40* pThis)
{
	pThis->tHook.Unlink();
	pThis->tFunction.Reset();
}
