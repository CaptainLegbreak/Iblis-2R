# 0x1413301A0
EQUAL. Under the object's SRW lock (+0x8): find the key's thread in the hash map at +0x38 (murmur fmix64, Find with end iterator as in verified 0x14064EA10), join it (WaitForSingleObject INFINITE, CloseHandle, clear handle), then erase the node from its bucket (release its shared reference with a local copy of the count pointer, free the node, unlink, count--).
