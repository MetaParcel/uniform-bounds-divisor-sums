"""Optional second implementation of the five short windows, using SymPy."""
from sympy import primerange,isprime
from pathlib import Path
import csv
rows=list(csv.reader((Path(__file__).resolve().parents[1]/'results/later-sample.tsv').open(),delimiter='\t'))
s={2:1,4:3,6:1,10:7,14:13,18:13,20:7,22:19,24:19}
for row in rows[1:]:
    lo,hi,mode,expected,score=map(int,row)
    n=w=0
    for p in primerange(lo+1,hi+1):
        forms={1:list(s),2:[4],3:[2],4:list(s)}[mode]
        for m in forms:
            q=m*p+1
            if isprime(q) and pow(3*pow(2,-s[m],q),p,q)==1:
                if (mode==4 and m<=4) or (mode==1 and (m==2 or (m==4 and p<=25600000000))):break
                n+=1
                w+=10**18//(q+1)
                break
    if (n,w)!=(expected,score): raise ValueError((row,n,w))
print("Five reference windows agree.")
