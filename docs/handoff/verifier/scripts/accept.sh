#!/bin/bash
# accept.sh COMMIT : I have read every guarded change up to COMMIT: take its state as the reviewed one
git -C /tmp/boardrepo ls-tree -r $1 tools Source/Include Source/Proto build/config.json build/toolchain.sha256 build/library_functions.json | grep -v 'Source/Include/D2R/Structs.h' > /home/claude/reviewed_guard.txt; cp /home/claude/reviewed_guard.txt /mnt/project-files/d2r/verifier/; wc -l < /home/claude/reviewed_guard.txt
