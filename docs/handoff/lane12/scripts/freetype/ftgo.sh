#!/bin/bash
# credit + consistency + list of the equal ones in /root/ftlist.txt
cd /home/claude/iblis-2r; python3 /root/ftdl/credit.py /root/x/ft/ok/*.cpp | grep False
sed -i -E '/^#define FT_(LOCAL|BASE|EXPORT|CALLBACK)(_DEF)?\( x \)/d' /root/x/ft/ok/*.cpp
python3 /root/fixc.py $(ls /root/x/ft/ok | sed 's/.cpp//') > /root/x/fixc.txt; grep -v " EQUAL" /root/x/fixc.txt; grep " EQUAL" /root/x/fixc.txt | cut -d' ' -f1 > /root/ftlist.txt; wc -l < /root/ftlist.txt
