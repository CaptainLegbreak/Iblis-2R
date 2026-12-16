// 0x0000000141536560  lane 2r-djd1
// Copy constructor of a handle {pointer, owned flag}: an owned, non-null pointer is duplicated through the shared
// handler; otherwise the pointer is shared as is. The copy's flag is normalised to 0 or 1 when it has a pointer.
struct Handler_141536560
{
    virtual void Slot00();
    virtual void* Duplicate(void* pValue);   // slot 0x08
};

Handler_141536560** sub_0000000141536450();   // 0x0000000141536450
// iblis: differs returns the address of the function-local static that holds the shared handler; the void() declaration came from a forwarder that ignores it

struct Handle_141536560
{
    void* pValue;      // +0x00
    int nOwned;        // +0x08

    Handle_141536560(const Handle_141536560& other);
};

// 0x0000000141536560
Handle_141536560::Handle_141536560(const Handle_141536560& other)
{
    pValue = other.nOwned && other.pValue ? (*sub_0000000141536450())->Duplicate(other.pValue) : other.pValue;
    nOwned = other.pValue ? other.nOwned != 0 : other.nOwned;
}
