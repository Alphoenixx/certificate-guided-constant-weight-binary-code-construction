from pathlib import Path
import argparse
p=argparse.ArgumentParser();p.add_argument('--n',type=int,choices=[42,43,44],default=44);p.add_argument('--out',required=True);a=p.parse_args()
q=7;blocks=[]
for slope in range(q):
 for intercept in range(q): blocks.append({7*i+((slope*i+intercept)%q) for i in range(6)})
for i in range(6): blocks.append({7*i+j for j in range(6)})
assert len(blocks)==55
for i,A in enumerate(blocks):
 for B in blocks[i+1:]: assert len(A&B)<=1
Path(a.out).write_text(f'# TD(6,7)+six internal group lines; n={a.n}\n'+'\n'.join(''.join('1' if x in S else '0' for x in range(a.n)) for S in blocks)+'\n')
