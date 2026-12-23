#!/bin/bash
# ship.sh VA... : claim, match work/VA/w.cpp, submit the equal ones (log in /tmp/ship.out)
/root/s/claim.sh "$@"; /root/s/sub.sh $(printf '%s=w ' "$@"); /root/s/submit.sh "$@"; echo SHIPPED
