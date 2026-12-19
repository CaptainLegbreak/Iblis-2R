# 0x140182E50

Twin of 0x14015C1C0 for another settings object: under the lock at 0x70, makes sure the entry array has room (0x140183050) and returns the entry at the active index 0x68; on the first call it sets the started flag at 0x78 and the entry's state to 1.

- The tree's only caller (0x140C891A0) declares it as `void*()`; the object pointer is still passed in rcx, so the definition takes it and carries an `iblis: differs` note.
