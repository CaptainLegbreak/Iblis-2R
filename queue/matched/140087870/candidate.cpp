typedef decltype(nullptr) nullptr_t;
template <class T> struct RemoveRef { typedef T Type; };
template <class T> struct RemoveRef<T&> { typedef T Type; };
template <class T> inline typename RemoveRef<T>::Type&& Move(T&& t) { return static_cast<typename RemoveRef<T>::Type&&>(t); }

struct Handle_140087870
{
	int nId;
	Handle_140087870(Handle_140087870&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
	~Handle_140087870();
};

struct Result_140087870
{
	void* p;
	~Result_140087870();
};

struct Inner_140087870
{
	Result_140087870* Add(Result_140087870* pResult, Handle_140087870* pHandle);   // 0x00000001400823D0
};
// Non-original: the first argument seen as the slot it is spilled to. The original builds the moved handle in that slot, over the argument.
union Slot_140087870
{
	Inner_140087870* pInner;
	int nId;
};
inline void* operator new(unsigned long long, void* p) noexcept { return p; }

// Moves the handle into a temporary and hands it to the holder; the result is written to pResult.
// 0x0000000140087870
Result_140087870* sub_0000000140087870(Slot_140087870 tSlot, Result_140087870* pResult, Handle_140087870&& tHandle)
{
	Inner_140087870* const pInner = tSlot.pInner;
	pInner->Add(pResult, new (&tSlot) Handle_140087870(Move(tHandle)));
	return pResult;
}
