# dd.sh VA: compact disassembly, 4 per line
python3 /home/claude/s/q.py d $1 | cut -c7- | sed 's/xmmword ptr/x/g;s/dword ptr/d/g;s/qword ptr/q/g;s/byte ptr/b/g;s/  */ /g;s/0x14\([0-9a-f]*\)$/>\1/' | paste - - - - | sed 's/\t/ | /g'
