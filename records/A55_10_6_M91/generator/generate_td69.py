from pathlib import Path
def pair(z):return z%3,z//3
def enc(a,b):return a%3+3*(b%3)
def add(x,y):
 a,b=pair(x);c,d=pair(y);return enc(a+c,b+d)
def mul(x,y):
 a,b=pair(x);c,d=pair(y);return enc(a*c+2*b*d,a*d+b*c)
B=[]
for a in range(9):
 for b in range(9):B.append({9*g+add(mul(a,g),b) for g in range(6)})
for g in range(6):B.append({9*g+y for y in range(6)})
assert len(B)==87
Path('A55_10_6_M87_TD69_PAD1.blocks').write_text('# TD(6,9), GF(9): x^2=2; padded one zero\n'+'\n'.join(''.join('1' if x in b else '0' for x in range(55)) for b in B)+'\n')
