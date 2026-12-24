typedef decltype(nullptr) nullptr_t;
template <class T> struct RemoveRef { typedef T Type; };
template <class T> struct RemoveRef<T&> { typedef T Type; };
template <class T> inline typename RemoveRef<T>::Type&& Move(T&& t) { return static_cast<typename RemoveRef<T>::Type&&>(t); }

struct Handle_140078A20
{
	int nId;
	Handle_140078A20(Handle_140078A20&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
	~Handle_140078A20();
};

struct Result_140078A20
{
	void* p;
	~Result_140078A20();
};

struct Inner_140078A20
{
	Result_140078A20* Add(Result_140078A20* pResult, Handle_140078A20* pHandle);   // 0x0000000140075F20
};
// Non-original: the first argument seen as the slot it is spilled to. The original builds the moved handle in that slot, over the argument.
union Slot_140078A20
{
	Inner_140078A20* pInner;
	int nId;
};
inline void* operator new(unsigned long long, void* p) noexcept { return p; }

// Moves the handle into a temporary and hands it to the holder; the result is written to pResult.
// 0x0000000140078A20
Result_140078A20* sub_0000000140078A20(Slot_140078A20 tSlot, Result_140078A20* pResult, Handle_140078A20&& tHandle)
{
	Inner_140078A20* const pInner = tSlot.pInner;
	pInner->Add(pResult, new (&tSlot) Handle_140078A20(Move(tHandle)));
	return pResult;
}
