#!/usr/bin/env python3
"""Generate PG(2,7), then pad its 57 coordinates with five zeros."""
import hashlib, json
from pathlib import Path
Q=7

def norm(v):
    v=tuple(x%Q for x in v)
    for x in v:
        if x:
            inv=pow(x,-1,Q)
            return tuple((y*inv)%Q for y in v)
    raise ValueError('zero vector')

points=sorted({norm((x,y,z)) for x in range(Q) for y in range(Q) for z in range(Q) if (x,y,z)!=(0,0,0)})
lines=sorted({norm((a,b,c)) for a in range(Q) for b in range(Q) for c in range(Q) if (a,b,c)!=(0,0,0)})
assert len(points)==57 and len(lines)==57
blocks=[]
for a,b,c in lines:
    B=[i for i,(x,y,z) in enumerate(points) if (a*x+b*y+c*z)%Q==0]
    assert len(B)==8
    blocks.append(B)
assert len({tuple(B) for B in blocks})==57
pairs=set()
for B in blocks:
    for i in range(8):
        for j in range(i):
            p=(B[j],B[i])
            assert p not in pairs
            pairs.add(p)
assert len(pairs)==57*56//2

def word(B,n):
    s=['0']*n
    for v in B:s[v]='1'
    return ''.join(s)
rows57=[word(B,57) for B in blocks]
rows62=[x+'00000' for x in rows57]
out=Path(__file__).resolve().parents[1]/'certificates'; out.mkdir(parents=True,exist_ok=True)
p57=out/'A57_14_8_M57_PG27.blocks'; p62=out/'A62_14_8_M57_PG27_PAD5.blocks'
p57.write_text('# PG(2,7): 57 points and 57 projective lines of size 8\n'+'\n'.join(rows57)+'\n')
p62.write_text('# PG(2,7) padded with five zero coordinates: A62 d14 w8 M57\n'+'\n'.join(rows62)+'\n')
report={'construction':'PG(2,7), normalized nonzero triples over F_7','source_parameters':{'n':57,'d':14,'w':8,'M':57},'target_seed_parameters':{'n':62,'d':14,'w':8,'M':57},'used_old_pairs':len(pairs),'expected_old_pairs':57*56//2,'source_sha256':hashlib.sha256(p57.read_bytes()).hexdigest(),'target_seed_sha256':hashlib.sha256(p62.read_bytes()).hexdigest()}
(out/'A62_14_8_M57_PG27_PAD5_EVIDENCE.json').write_text(json.dumps(report,indent=2)+'\n')
print(json.dumps(report,indent=2))
