.altmacro
m=0
l=0
dc=0
d=0
sc=0
lp=0
cl=0
ds=0
pd=0
fn=0
fc=0
gd=0
lk=0
.macro df n,i:vararg
.macro \n
\i
.endm
.endm
.macro pu
str x0,[sp,#-16]!
m=1
.endm
.macro x
.if l>dc
ldr x0,[sp]
ldr x0,[x0]
str x0,[sp]
.endif
l=0
.endm
df s,str x0,[sp]
.macro bp
x
ldr x1,[sp],#16
ldr x0,[sp]
.endm
.macro t i
bp
\i x0,x0,x1
s
.endm
.macro u c
bp
cmp x0,x1
cset x0,\c
s
.endm
.macro w i:vararg
x
ldr x0,[sp]
\i
s
.endm
.macro y n
\n:
.endm
.macro v i,n,k
\i \n\k
.endm
.macro z k,j
ldr x1,[sp]
ldr x0,[x1]
add x2,x0,#\k
str x2,[x1]
str x\j,[sp]
l=0
.endm
.macro di
.if m
add sp,sp,#16
.endif
.if gd
.data
.quad lk
.text
gd=0
.endif
m=0
l=0
dc=0
.endm
.macro I
di
ds=0
.endm
.irp i,A,C,D,G,H
df Y\i,di
.endr
.irp i,F,I
.macro Y\i
pd=ds
di
.endm
.endr
df A
df E
df J
df C,I
.macro ZN v
lk=\v
x
ldr x0,=\v
pu
.endm
.macro ZT s:vararg
x
bl 0f
.asciz \s
.p2align 2
0:mov x0,x30
pu
.endm
.macro ZV a
.if pd
ZL \a
.endif
x
.if f_\a*(f_\a==fn)
ldr x0,=v_\a
sub x0,x29,x0
.else
adrp x0,g_\a@PAGE
add x0,x0,g_\a@PAGEOFF
.endif
pu
l=1
.endm
.macro ZL a
f_\a=fn
.if fn
n=n+8
v_\a=n
.else
.data
.p2align 3
g_\a:
.text
gd=1
lk=0
.endif
dc=1
ds=1
pd=0
.endm
.macro ZK f
x
sub sp,sp,#144
adrp x0,_\f@GOTPAGE
ldr x0,[x0,_\f@GOTPAGEOFF]
stp xzr,x0,[sp,#128]
m=0
.endm
.macro YB
x
ldr x0,[sp],#16
ldr x1,[sp,#128]
add x2,x1,#15
and x2,x2,#15
str x0,[sp,x2,lsl #3]
add x1,x1,#1
str x1,[sp,#128]
m=0
.endm
.macro B
.if m
YB
.endif
ldr x0,[sp,#120]
ldp x1,x2,[sp]
ldp x3,x4,[sp,#16]
ldp x5,x6,[sp,#32]
ldr x7,[sp,#48]
ldr x16,[sp,#136]
blr x16
add sp,sp,#144
pu
.endm
.macro ZF f
.globl _\f
_\f:
stp x29,x30,[sp,#-16]!
mov x29,sp
b 2f
3:
n=0
m=0
fc=fc+1
fn=fc
.endm
.macro W
mov x0,#0
1:mov sp,x29
ldp x29,x30,[sp],#16
ret
2:ldr x9,=n*2+80
sub sp,sp,x9
stp x1,x0,[x29,#-16]
stp x3,x2,[x29,#-32]
stp x5,x4,[x29,#-48]
stp x7,x6,[x29,#-64]
b 3b
.ltorg
fn=0
.endm
.macro X
x
ldr x0,[sp]
b 1f
.endm
.macro Y
x
ldr x0,[sp],#16
ldr x1,[sp]
str x0,[x1]
s
.endm
.macro ZQ
l=0
dc=0
.endm
.macro ZU
ZQ
ldr x1,[sp]
ldr x0,[x1]
pu
.endm
.macro K
w neg x0,x0
lk=-lk
.endm
.macro L
w cmp x0,#0
cset x0,eq
s
.endm
df M,w mvn x0,x0
.macro N
x
l=1
.endm
.macro O
l=0
.endm
df P,z 1,2
df Q,z -1,2
df ZP,z 1,0
df ZM,z -1,0
df Z,t mul
df a,t sdiv
.macro c
bp
sdiv x2,x0,x1
msub x0,x2,x1,x0
s
.endm
df d,t add
df e,t sub
df f,t lsl
df g,t asr
df h,u lt
df i,u gt
df j,u le
df k,u ge
df l,u eq
df m,u ne
df n,t and
df o,t eor
df p,t orr
.macro lg i
x
sc=sc+1
ldr x0,[sp]
cmp x0,#0
cset x0,ne
s
v <\i x0,>,%(sc+1000),f
.endm
df ZA,lg cbz
df ZR,lg cbnz
.macro q
x
ldr x1,[sp],#16
cmp x1,#0
cset x0,ne
s
y %(sc+1000)
sc=sc-1
.endm
df r,q
.macro ZS k
lq\k=lp
lc\k=cl
lp=d
.endm
.macro ZX k
lp=lq\k
cl=lc\k
.endm
.macro ZI
d=d+1
h=0
.endm
.macro ZW
ZI
ZS %d
cl=d*4
y %cl
.endm
.macro ZO
ZI
h=1
ZS %d
cl=d*4+2
.endm
.macro H
x
.if h
I
v b,%(d*4),b
y %(d*4+3)
.else
ldr x0,[sp],#16
v <cbz x0,>,%(d*4+1),f
.endif
m=0
.endm
.macro R
y %(d*4+1)
d=d-1
.endm
.macro ZE
v b,%(d*4+2),f
y %(d*4+1)
.endm
.macro S
y %(d*4+2)
d=d-1
.endm
.macro T
ZX %d
R
.endm
df U,v b,%(d*4),b
df V,v b,%(d*4+2),b
.macro F
I
y %(d*4)
.endm
.macro G
.if m
x
ldr x0,[sp],#16
v <cbz x0,>,%(d*4+1),f
.endif
v b,%(d*4+3),f
y %(d*4+2)
m=0
.endm
df ZB,v b,%(lp*4+1),f
df ZC,v b,%cl,b
.macro D
x
ldr x1,[sp],#16
ldr x0,[sp]
.if gd
.data
.quad .+8
.space 8*lk
.text
gd=0
dc=0
.elseif dc
lsl x1,x1,#3
add x1,x1,#15
and x1,x1,#-16
sub sp,sp,x1
mov x1,sp
str x1,[x0]
pu
dc=0
.else
add x0,x0,x1,lsl #3
s
l=1
.endif
.endm
