#!/usr/bin/env python3
"""Generate the 56 lines of AG(2,7), then zero-pad from 49 to 53 coordinates."""
import hashlib, json
from pathlib import Path

Q=7
blocks=[]
# Point index for (x,y) is 7*x+y, giving coordinates 0..48.
for m in range(Q):
    for b in range(Q):
        blocks.append(sorted(Q*x+((m*x+b)%Q) for x in range(Q)))
for c in range(Q):
    blocks.append(sorted(Q*c+y for y in range(Q)))
assert len(blocks)==56 and len({tuple(x) for x in blocks})==56
pairs=set()
for B in blocks:
    assert len(B)==7 and len(set(B))==7
    for i in range(7):
        for j in range(i):
            p=(B[j],B[i])
            assert p not in pairs
            pairs.add(p)
assert len(pairs)==49*48//2, f'AG(2,7) must cover every old pair exactly once; got {len(pairs)}'

def word(B,n):
    s=['0']*n
    for v in B:s[v]='1'
    return ''.join(s)
rows49=[word(B,49) for B in blocks]
rows53=[x+'0000' for x in rows49]
out=Path(__file__).resolve().parents[1]/'certificates'
out.mkdir(parents=True,exist_ok=True)
p49=out/'A49_12_7_M56_AG27.blocks'
p53=out/'A53_12_7_M56_AG27_PAD4.blocks'
p49.write_text('# AG(2,7): 49 points, 56 affine lines of size 7\n'+'\n'.join(rows49)+'\n')
p53.write_text('# AG(2,7) padded with four zero coordinates: A53 d12 w7 M56\n'+'\n'.join(rows53)+'\n')
report={
 'construction':'AG(2,7), lines y=m*x+b plus x=c over F_7',
 'source_parameters':{'n':49,'d':12,'w':7,'M':56},
 'target_seed_parameters':{'n':53,'d':12,'w':7,'M':56},
 'used_old_pairs':len(pairs),
 'expected_old_pairs':49*48//2,
 'source_sha256':hashlib.sha256(p49.read_bytes()).hexdigest(),
 'target_seed_sha256':hashlib.sha256(p53.read_bytes()).hexdigest(),
}
(out/'A53_12_7_M56_AG27_PAD4_EVIDENCE.json').write_text(json.dumps(report,indent=2)+'\n')
print(json.dumps(report,indent=2))
