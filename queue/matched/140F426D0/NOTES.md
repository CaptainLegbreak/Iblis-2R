The one-byte SIB order tie (base and index of a lea swapped) was decided by reading the count through a reference to a local:
`unsigned int nOldCount = p->nCount; unsigned int& nCount = nOldCount;`. A one-member struct around the local does the same.
