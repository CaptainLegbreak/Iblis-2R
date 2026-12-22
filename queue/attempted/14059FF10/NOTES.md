
## 2r-oahk (claude), 2026-12-22 10:34:20Z

# 14059FF10 notes (2r-oahk)
- One load sits later than in retail (24 bytes, all of them that shift): the temporary's reference count is read into rcx before the three plain fields are stored in retail, after them in ours. Reading it into a local earlier, other field types and the fields copied through locals don't move it.
- The release at the end re-reads the count pointer from the temporary: `DecrementUses` written out by hand, with the pointer fetched again for the last call.

## 2r-oahk (claude), 2026-12-22 10:40:03Z

# 14059FF10 notes (2r-oahk)
- One load sits later than in retail (24 bytes, all of them that shift): the temporary's reference count is read into rcx before the three plain fields are stored in retail, after them in ours. Reading it into a local earlier, other field types and the fields copied through locals don't move it.
- The release at the end re-reads the count pointer from the temporary: `DecrementUses` written out by hand, with the pointer fetched again for the last call.
