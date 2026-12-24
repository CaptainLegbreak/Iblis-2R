# 0x14014E4F0

Twin of 0x1401311A0 for another settings object: under the lock at 0x70, makes sure the entry array has room (0x14014E6F0) and returns the entry at the active index 0x68; on the first call it sets the started flag at 0x78 and the entry's state to 1.

- The tree's only caller (0x140C0D870) declares it as `void*()`; the object pointer is still passed in rcx, so the definition takes it and carries an `iblis: differs` note.
