"""Verify the complete odd progression certificate with elementary integers."""
from hashlib import sha256
from pathlib import Path
from math import isqrt
from json import dumps

def check(ok):
    if not ok:
        raise ValueError("certificate failed")

def rows(stem):
    with (Path(__file__).resolve().parents[1]/'data'/(stem+'.tsv')).open() as fp:
        for line in fp:
            yield list(map(int,line.split()))

# All primality decisions have inputs below 50,000,000.
small=[]
for i in range(2,7073):
    if all(i%p for p in small if p*p<=i):
        small.append(i)

def factors(n):
    check(1<=n<=50000000)
    for p in small:
        if p*p>n: break
        if n%p==0:
            m=1
            while n%p==0:
                n//=p
                m*=p
            yield p,m
    if n>1: yield n,n

def prime(p):
    check(p>1 and list(factors(p))==[(p,p)])

def product(a):
    while len(a)>1:
        a=[a[i]*a[i+1] for i in range(0,len(a)-1,2)]+(a[-1:] if len(a)%2 else [])
    return a[0]

def project(n):
    x,g=0,1
    for p,h in factors(n):
        m,y=crt.get(p,(1,0))
        h=min(h,m)
        if h>1:
            x+=g*((y-x)*pow(g,-1,h)%h)
            g*=h
    return x,g

crt={}
for p,h,r in rows('crt'):
    check(2<=p<=25000000 and p not in crt and 0<=r<h)
    prime(p)
    j=h
    while j>1 and j%p==0: j//=p
    check(j==1 and h>1)
    crt[p]=(h,r)
period=product([m for m,_ in crt.values()])
check(len(crt)==126793 and period.bit_length()==2778567)
check(sha256(format(period,'x').encode()).hexdigest()=='dab2e58359dc9faae90798ca62b32a25eff60fe2e300946a34e6e388c58e4630')
residues=[]
for m in range(2,25,2):
    s,g=project(m)
    check(g==m)
    residues.append(s)
check(residues==[1,3,1,3,7,7,13,3,13,7,19,19])
num,den=[],[]
last=3
for q,e in rows('powers'):
    check(last<q<=50000000 and 1<=e<=12)
    prime(q)
    last=q
    w=q**e
    phi=w//q*(q-1)
    check(w<=50000000)
    a,g=project(phi)
    check(pow(2,g,w)==1 and pow(2,a,w)==3)
    num.append(q*w-1)
    den.append(w*(q-1))
P,Q=product(num),product(den)
check(len(num)==126612)
for x,expected in [(P,'0da25d789ae2f5ce1714301b47b3ad119cf6a0a30b421efcb980dd0931b4b8e7'),
                   (Q,'c2d33400b7a98372559c0b6014dda92ca8d9606149e78a02224756f37ec5a672')]:
    check(sha256(format(x,'x').encode()).hexdigest()==expected)
floor=1602017587267396
check(0<10**15*P-floor*Q<Q)
print(dumps(dict(coordinates=len(crt),max_coordinate_prime=max(crt),period_bits=period.bit_length(),
                 targets=len(num),max_target_prime=last,residues=residues,
                 product_bits=[P.bit_length(),Q.bit_length()],strict_floor_1e15=floor),indent=2))
